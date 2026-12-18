#include "SocialAndIntimacy/DialogueComponent.h"
#include "Core/MAGameplayTags.h"

UDialogueComponent::UDialogueComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDialogueComponent::SeedDemoDialogue()
{
	if (DialogueNodes.Num() > 0)
	{
		return;
	}

	FDialogueNode Root;
	Root.NodeId = TEXT("Intro");
	Root.NPCLine = FText::FromString(TEXT("Silver Halo Guild keeps the cameras off in this alley. What do you want—protection, black-market manuals, or something more personal?"));

	FDialogueChoice MindCheck;
	MindCheck.ChoiceText = FText::FromString(TEXT("[Mind] Read her micro-expressions for hidden guild leverage."));
	MindCheck.RequiredPlayerTag = MAGameplayTags::Gift_Mind;
	MindCheck.NextNodeId = TEXT("SecretIntel");
	MindCheck.TrustDelta = 10.0f;
	MindCheck.CorruptionDelta = 5.0f;

	FDialogueChoice FlirtChoice;
	FlirtChoice.ChoiceText = FText::FromString(TEXT("Forget the guild. Tell me what it takes to earn a private meeting."));
	FlirtChoice.NextNodeId = TEXT("PrivateOffer");
	FlirtChoice.AttractionDelta = 20.0f;
	FlirtChoice.AffinityDelta = 8.0f;

	FDialogueChoice ForceChoice;
	ForceChoice.ChoiceText = FText::FromString(TEXT("[Coerce] Hand over the restricted archive key now—or find out what happens."));
	ForceChoice.NextNodeId = TEXT("Coerced");
	ForceChoice.DistrictHeatDelta = 12.0f;
	ForceChoice.CorruptionDelta = 8.0f;
	ForceChoice.bTriggersIntimacy = true;
	ForceChoice.IntimacyApproach = EIntimacyApproach::Forced;

	Root.Choices = { MindCheck, FlirtChoice, ForceChoice };

	FDialogueNode SecretNode;
	SecretNode.NodeId = TEXT("SecretIntel");
	SecretNode.NPCLine = FText::FromString(TEXT("Tch... you noticed. Fine. The Guild Council isn't hunting rogue cultivators—they're harvesting dual-core fragments from them."));

	FDialogueNode OfferNode;
	OfferNode.NodeId = TEXT("PrivateOffer");
	OfferNode.NPCLine = FText::FromString(TEXT("Bold. Meet me upstairs when your heat cools down—or prove you're worth the risk right now."));

	FDialogueChoice ConsensualIntimacy;
	ConsensualIntimacy.ChoiceText = FText::FromString(TEXT("Lock the door. Let's share energy and trust."));
	ConsensualIntimacy.MinAffinity = 15.0f;
	ConsensualIntimacy.bTriggersIntimacy = true;
	ConsensualIntimacy.IntimacyApproach = EIntimacyApproach::Consensual;
	OfferNode.Choices = { ConsensualIntimacy };

	DialogueNodes = { Root, SecretNode, OfferNode };
}

bool UDialogueComponent::GetNodeById(FName NodeId, FDialogueNode& OutNode) const
{
	for (const FDialogueNode& Node : DialogueNodes)
	{
		if (Node.NodeId == NodeId)
		{
			OutNode = Node;
			return true;
		}
	}
	return false;
}

TArray<FDialogueChoice> UDialogueComponent::GetAvailableChoices(
	FName NodeId,
	const FGameplayTagContainer& PlayerTags,
	const FNPCRelationshipState& Relationship) const
{
	TArray<FDialogueChoice> Available;
	FDialogueNode Node;
	if (!GetNodeById(NodeId, Node))
	{
		return Available;
	}

	for (const FDialogueChoice& Choice : Node.Choices)
	{
		const bool bTagOk = !Choice.RequiredPlayerTag.IsValid() || PlayerTags.HasTag(Choice.RequiredPlayerTag);
		const bool bStatsOk = Relationship.Affinity >= Choice.MinAffinity && Relationship.Corruption >= Choice.MinCorruption;
		if (bTagOk && bStatsOk)
		{
			Available.Add(Choice);
		}
	}
	return Available;
}

FName UDialogueComponent::SelectChoice(
	const FDialogueChoice& Choice,
	FNPCRelationshipState& InOutRelationship,
	FPlayerInfamyState& InOutInfamy) const
{
	InOutRelationship.Affinity = FMath::Clamp(InOutRelationship.Affinity + Choice.AffinityDelta, 0.0f, 100.0f);
	InOutRelationship.Trust = FMath::Clamp(InOutRelationship.Trust + Choice.TrustDelta, 0.0f, 100.0f);
	InOutRelationship.Attraction = FMath::Clamp(InOutRelationship.Attraction + Choice.AttractionDelta, 0.0f, 100.0f);
	InOutRelationship.Corruption = FMath::Clamp(InOutRelationship.Corruption + Choice.CorruptionDelta, 0.0f, 100.0f);
	InOutInfamy.DistrictHeat = FMath::Clamp(InOutInfamy.DistrictHeat + Choice.DistrictHeatDelta, 0.0f, 100.0f);

	return Choice.NextNodeId;
}
