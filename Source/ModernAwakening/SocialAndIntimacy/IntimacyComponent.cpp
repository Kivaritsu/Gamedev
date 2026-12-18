#include "SocialAndIntimacy/IntimacyComponent.h"

UIntimacyComponent::UIntimacyComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UIntimacyComponent::CanInitiateIntimacy(const FNPCRelationshipState& Relationship, EIntimacyApproach Approach, bool bTargetSubduedOrTrapped) const
{
	if (bIsSceneActive)
	{
		return false;
	}

	switch (Approach)
	{
	case EIntimacyApproach::Consensual:
		return Relationship.Attraction >= 60.0f && Relationship.Trust >= 40.0f;
	case EIntimacyApproach::SeductionOrManipulation:
		return Relationship.Attraction >= 35.0f || Relationship.Trust >= 30.0f;
	case EIntimacyApproach::Corrupted:
		return Relationship.Corruption >= 50.0f;
	case EIntimacyApproach::Forced:
		return bTargetSubduedOrTrapped || Relationship.SubmissionFear >= 70.0f;
	default:
		return false;
	}
}

bool UIntimacyComponent::StartIntimacyScene(AActor* PartnerActor, AActor* StageAnchor, EIntimacyPresentationMode Mode, EIntimacyApproach Approach)
{
	if (bIsSceneActive || !PartnerActor)
	{
		return false;
	}

	bIsSceneActive = true;
	CurrentPartner = PartnerActor;
	CurrentApproach = Approach;

	if (Mode == EIntimacyPresentationMode::Full3DAnimated && StageAnchor)
	{
		if (AActor* OwnerActor = GetOwner())
		{
			OwnerActor->SetActorTransform(StageAnchor->GetActorTransform());
		}
	}

	OnIntimacySceneStarted.Broadcast(PartnerActor, Mode, Approach);

	if (AvailableActs.Num() > 0)
	{
		SwitchIntimacyAct(AvailableActs[0].ActId);
	}

	return true;
}

bool UIntimacyComponent::SwitchIntimacyAct(FName ActId)
{
	if (!bIsSceneActive)
	{
		return false;
	}

	const bool bExists = AvailableActs.ContainsByPredicate([ActId](const FIntimacyActDefinition& Def)
	{
		return Def.ActId == ActId;
	});

	if (!bExists)
	{
		return false;
	}

	CurrentActId = ActId;
	OnIntimacyActChanged.Broadcast(ActId);
	return true;
}

void UIntimacyComponent::EndIntimacyScene(FNPCRelationshipState& InOutRelationship, FPlayerInfamyState& InOutPlayerInfamy, bool bTriggerDualCultivation)
{
	if (!bIsSceneActive)
	{
		return;
	}

	InOutRelationship.IntimateEncountersCount++;
	ApplyApproachConsequences(InOutRelationship, InOutPlayerInfamy);

	AActor* FinishedPartner = CurrentPartner;
	const EIntimacyApproach FinishedApproach = CurrentApproach;
	bIsSceneActive = false;
	CurrentPartner = nullptr;
	CurrentActId = NAME_None;

	OnIntimacySceneEnded.Broadcast(FinishedPartner, FinishedApproach, bTriggerDualCultivation);
}

void UIntimacyComponent::ApplyApproachConsequences(FNPCRelationshipState& Rel, FPlayerInfamyState& Infamy) const
{
	switch (CurrentApproach)
	{
	case EIntimacyApproach::Consensual:
		Rel.Affinity = FMath::Clamp(Rel.Affinity + 5.0f, 0.0f, 100.0f);
		Rel.Trust = FMath::Clamp(Rel.Trust + 4.0f, 0.0f, 100.0f);
		break;

	case EIntimacyApproach::SeductionOrManipulation:
		Rel.Attraction = FMath::Clamp(Rel.Attraction + 6.0f, 0.0f, 100.0f);
		Rel.Corruption = FMath::Clamp(Rel.Corruption + 5.0f, 0.0f, 100.0f);
		Infamy.CorruptionAlignment = FMath::Clamp(Infamy.CorruptionAlignment + 2.0f, 0.0f, 100.0f);
		break;

	case EIntimacyApproach::Corrupted:
		Rel.Corruption = FMath::Clamp(Rel.Corruption + 10.0f, 0.0f, 100.0f);
		Rel.SubmissionFear = FMath::Clamp(Rel.SubmissionFear + 6.0f, 0.0f, 100.0f);
		Infamy.CorruptionAlignment = FMath::Clamp(Infamy.CorruptionAlignment + 5.0f, 0.0f, 100.0f);
		break;

	case EIntimacyApproach::Forced:
		Rel.Affinity = FMath::Clamp(Rel.Affinity - 25.0f, 0.0f, 100.0f);
		Rel.Trust = FMath::Clamp(Rel.Trust - 30.0f, 0.0f, 100.0f);
		Rel.SubmissionFear = FMath::Clamp(Rel.SubmissionFear + 20.0f, 0.0f, 100.0f);
		Rel.Corruption = FMath::Clamp(Rel.Corruption + 12.0f, 0.0f, 100.0f);
		Infamy.DistrictHeat = FMath::Clamp(Infamy.DistrictHeat + 15.0f, 0.0f, 100.0f);
		Infamy.UnderworldNotoriety = FMath::Clamp(Infamy.UnderworldNotoriety + 8.0f, 0.0f, 100.0f);
		Infamy.CorruptionAlignment = FMath::Clamp(Infamy.CorruptionAlignment + 12.0f, 0.0f, 100.0f);
		break;
	}
}
