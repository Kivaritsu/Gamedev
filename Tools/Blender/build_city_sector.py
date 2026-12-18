"""
Blender 4.4 City Sector generator for Project: Modern Awakening.
Builds the 6-District Corrupted Dystopian City blockout (Safehouse Exterior,
Neon Plaza, Public Hunter Bureau, Aether Corp R&D Tower, Black Market Alley,
and Contaminated Outskirts Shrine), exports .blend/.fbx/.glb, and renders an overview.
"""

import math
import os
import bpy
from mathutils import Vector

WORKSPACE_DIR = r"c:\Users\hakim\OneDrive\Desktop\Devgame"
ARTIFACT_DIR = r"C:\Users\hakim\.gemini\antigravity\brain\9dbd075f-aded-45f1-9c0e-f76f8a81b472"


def make_mat(name, color, rough=0.6, metal=0.0, em_col=None, em_str=0.0):
    mat = bpy.data.materials.new(name=name)
    mat.use_nodes = True
    bsdf = mat.node_tree.nodes.get("Principled BSDF")
    bsdf.inputs["Base Color"].default_value = (*color, 1.0)
    bsdf.inputs["Roughness"].default_value = rough
    bsdf.inputs["Metallic"].default_value = metal
    if em_col and em_str > 0:
        bsdf.inputs["Emission Color"].default_value = (*em_col, 1.0)
        bsdf.inputs["Emission Strength"].default_value = em_str
    return mat


def add_box(name, loc, scale, mat, col):
    bpy.ops.mesh.primitive_cube_add(size=1.0, location=loc)
    obj = bpy.context.active_object
    obj.name = name
    obj.scale = scale
    obj.data.materials.append(mat)
    for c in list(obj.users_collection):
        c.objects.unlink(obj)
    col.objects.link(obj)
    return obj


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    col = bpy.data.collections.new("CitySector")
    bpy.context.scene.collection.children.link(col)

    m_asphalt = make_mat("City_Asphalt", (0.03, 0.035, 0.048), rough=0.45)
    m_sidewalk = make_mat("City_Sidewalk", (0.09, 0.10, 0.13), rough=0.78)
    m_tower = make_mat("City_TowerConcrete", (0.05, 0.06, 0.085), rough=0.65)
    m_steel = make_mat("City_Steel", (0.22, 0.25, 0.30), rough=0.35, metal=0.85)
    m_cyan = make_mat("City_NeonCyan", (0.2, 0.85, 1.0), em_col=(0.2, 0.85, 1.0), em_str=5.0)
    m_magenta = make_mat("City_NeonMagenta", (0.95, 0.22, 0.65), em_col=(0.95, 0.22, 0.65), em_str=4.5)
    m_amber = make_mat("City_WarmLamp", (1.0, 0.72, 0.35), em_col=(1.0, 0.72, 0.35), em_str=5.0)
    m_emerald = make_mat("City_ShrineGlow", (0.2, 0.95, 0.58), em_col=(0.2, 0.95, 0.58), em_str=5.5)

    # 64m x 64m Urban Asphalt + Cross-Avenue Sidewalks + Monorail Skybridge
    add_box("Asphalt_Ground", (0, 0, -0.15), (68.0, 68.0, 0.3), m_asphalt, col)
    for sx, sy, w, d in [
        (-16, -16, 20, 20), (16, -16, 20, 20), (-16, 16, 20, 20), (16, 16, 20, 20)
    ]:
        add_box(f"BlockPad_{sx}_{sy}", (sx, sy, 0.08), (w, d, 0.16), m_sidewalk, col)

    add_box("Monorail_Track", (0, 4.0, 7.5), (64.0, 2.8, 0.9), m_steel, col)
    for px in (-20, 0, 20):
        add_box(f"Monorail_Pillar_{px}", (px, 4.0, 3.75), (1.1, 1.1, 7.5), m_steel, col)

    # District 1: Safehouse Exterior (South Center)
    add_box("D1_SafehouseBuilding", (0, -21, 3.5), (11.0, 7.5, 7.0), m_tower, col)
    add_box("D1_SafehouseSign", (0, -17.2, 3.2), (3.2, 0.12, 0.5), m_cyan, col)

    # District 2: Neon Commercial Plaza & Silver Halo VIP Club (East)
    add_box("D2_NeonClub", (18, 0, 8.0), (12.0, 14.0, 16.0), m_tower, col)
    add_box("D2_Billboard", (11.8, 0, 7.5), (0.2, 6.0, 3.2), m_magenta, col)

    # District 3: Public Hunter Bureau & Dojos (North-West)
    add_box("D3_HunterBureau", (-18, 17, 7.5), (14.0, 12.0, 15.0), m_tower, col)
    add_box("D3_BureauBanner", (-10.9, 17, 5.5), (0.2, 5.5, 1.2), m_cyan, col)

    # District 4: Aether Corp R&D Megatower (North-East)
    add_box("D4_AetherTower", (18, 18, 16.0), (13.0, 13.0, 32.0), m_tower, col)
    for wz in (6, 12, 18, 24):
        add_box(f"D4_Ring_{wz}", (18, 18, wz), (13.2, 13.2, 0.35), m_cyan, col)

    # District 5: Black Market Alley & Syndicate Stalls (South-West)
    add_box("D5_MarketBuilding", (-19, -16, 4.5), (12.0, 10.0, 9.0), m_tower, col)
    add_box("D5_MarketNeon", (-12.9, -16, 3.4), (0.15, 4.0, 0.5), m_amber, col)

    # District 6: Contaminated Outskirts Shrine (South-East)
    add_box("D6_ShrineAltar", (19, -18, 0.4), (4.5, 4.5, 0.8), m_sidewalk, col)
    add_box("D6_ShrineMonolith", (19, -18, 2.2), (0.9, 0.9, 3.0), m_emerald, col)

    # Streetlamps along Main Avenue
    for lx in (-8, 8):
        for ly in (-12, 12):
            add_box(f"LampPole_{lx}_{ly}", (lx, ly, 2.2), (0.14, 0.14, 4.4), m_steel, col)
            add_box(f"LampHead_{lx}_{ly}", (lx, ly, 4.45), (0.45, 0.45, 0.2), m_amber, col)

    # Lighting & Overview Camera
    sun_d = bpy.data.lights.new("CityMoon", 'SUN')
    sun_d.color = (0.45, 0.62, 0.95)
    sun_d.energy = 1.6
    sun_o = bpy.data.objects.new("CityMoon", sun_d)
    sun_o.rotation_euler = (math.radians(48), math.radians(25), 0)
    col.objects.link(sun_o)

    os.makedirs(os.path.join(WORKSPACE_DIR, "Content", "Blender"), exist_ok=True)
    os.makedirs(os.path.join(WORKSPACE_DIR, "Content", "Models"), exist_ok=True)

    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(WORKSPACE_DIR, "Content", "Blender", "ModernAwakening_CitySector.blend"))
    bpy.ops.export_scene.fbx(filepath=os.path.join(WORKSPACE_DIR, "Content", "Models", "CitySector.fbx"), apply_scale_options='FBX_SCALE_UNITS')
    bpy.ops.export_scene.gltf(filepath=os.path.join(WORKSPACE_DIR, "Content", "Models", "CitySector.glb"), export_format='GLB')

    scene = bpy.context.scene
    scene.render.engine = 'CYCLES'
    scene.cycles.device = 'CPU'
    scene.cycles.samples = 24
    scene.cycles.use_denoising = True
    scene.render.resolution_x = 840
    scene.render.resolution_y = 520

    world = bpy.data.worlds.new("CityNightWorld")
    scene.world = world
    world.use_nodes = True
    bg = world.node_tree.nodes.get("Background")
    if bg:
        bg.inputs["Color"].default_value = (0.015, 0.022, 0.045, 1.0)
        bg.inputs["Strength"].default_value = 0.6

    cam_d = bpy.data.cameras.new("CityOverviewCam")
    cam_d.lens = 28.0
    cam_o = bpy.data.objects.new("CityOverviewCam", cam_d)
    col.objects.link(cam_o)
    cam_o.location = (-28.0, -34.0, 18.0)
    cam_o.rotation_euler = (Vector((4.0, 2.0, 4.0)) - cam_o.location).to_track_quat('-Z', 'Y').to_euler()
    scene.camera = cam_o
    scene.render.filepath = os.path.join(ARTIFACT_DIR, "city_blender_render.png")
    bpy.ops.render.render(write_still=True)
    print("CITY_BLENDER_SUCCESS", flush=True)


if __name__ == "__main__":
    main()
