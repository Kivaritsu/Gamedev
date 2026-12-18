"""
Blender 4.4 generator for Project: Modern Awakening.
Builds a moody RDR2-inspired PBR enclosed 3D Training Room (dark concrete walls,
baseboards, wall mirror, bench, dumbbells, punching bag, shrine, archive terminal)
and a continuous-lofted, subsurf-sculpted 3D Vespera Vance matching the sapphire-butterfly art.
"""

import math
import os
import bpy
import bmesh
from mathutils import Vector

WORKSPACE_DIR = r"c:\Users\hakim\OneDrive\Desktop\Devgame"
ARTIFACT_DIR = r"C:\Users\hakim\.gemini\antigravity\brain\9dbd075f-aded-45f1-9c0e-f76f8a81b472"


def clear_scene():
    bpy.ops.wm.read_factory_settings(use_empty=True)


def ensure_collection(name):
    col = bpy.data.collections.new(name)
    bpy.context.scene.collection.children.link(col)
    return col


def link_to_collection(obj, col):
    for c in list(obj.users_collection):
        c.objects.unlink(obj)
    col.objects.link(obj)


def set_smooth(obj):
    if obj.type == 'MESH':
        for poly in obj.data.polygons:
            poly.use_smooth = True


def add_subsurf(obj, levels=2):
    mod = obj.modifiers.new(name="Subsurf", type='SUBSURF')
    mod.levels = levels
    mod.render_levels = levels


def make_pbr_mat(name, base_color, roughness=0.5, metallic=0.0, subsurface=0.0,
                 emission_color=None, emission_strength=0.0, alpha=1.0, coat=0.0):
    mat = bpy.data.materials.new(name=name)
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    bsdf.inputs["Base Color"].default_value = (*base_color, 1.0)
    bsdf.inputs["Roughness"].default_value = roughness
    bsdf.inputs["Metallic"].default_value = metallic
    if "Subsurface Weight" in bsdf.inputs:
        bsdf.inputs["Subsurface Weight"].default_value = subsurface
    if "Subsurface Scale" in bsdf.inputs and subsurface > 0:
        bsdf.inputs["Subsurface Scale"].default_value = 0.012
    if "Coat Weight" in bsdf.inputs and coat > 0:
        bsdf.inputs["Coat Weight"].default_value = coat
    if "Alpha" in bsdf.inputs:
        bsdf.inputs["Alpha"].default_value = alpha
    if emission_color and emission_strength > 0:
        bsdf.inputs["Emission Color"].default_value = (*emission_color, 1.0)
        bsdf.inputs["Emission Strength"].default_value = emission_strength
    return mat


def make_wood_floor_mat():
    mat = make_pbr_mat("Mat_HardwoodFloor", (0.09, 0.055, 0.038), roughness=0.32)
    nt = mat.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    tc = nt.nodes.new("ShaderNodeTexCoord")
    brick = nt.nodes.new("ShaderNodeTexBrick")
    brick.inputs["Color1"].default_value = (0.10, 0.06, 0.04, 1.0)
    brick.inputs["Color2"].default_value = (0.065, 0.038, 0.025, 1.0)
    brick.inputs["Mortar"].default_value = (0.018, 0.012, 0.009, 1.0)
    brick.inputs["Scale"].default_value = 14.0
    brick.inputs["Mortar Size"].default_value = 0.010
    brick.inputs["Row Height"].default_value = 0.16
    nt.links.new(tc.outputs["Object"], brick.inputs["Vector"])
    nt.links.new(brick.outputs["Color"], bsdf.inputs["Base Color"])
    return mat


def make_concrete_wall_mat():
    mat = make_pbr_mat("Mat_ConcreteWall", (0.045, 0.055, 0.075), roughness=0.82)
    nt = mat.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    tc = nt.nodes.new("ShaderNodeTexCoord")
    noise = nt.nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = 8.0
    noise.inputs["Detail"].default_value = 10.0
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].color = (0.032, 0.038, 0.052, 1.0)
    ramp.color_ramp.elements[1].color = (0.068, 0.078, 0.105, 1.0)
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.18
    nt.links.new(tc.outputs["Object"], noise.inputs["Vector"])
    nt.links.new(noise.outputs["Fac"], ramp.inputs["Fac"])
    nt.links.new(ramp.outputs["Color"], bsdf.inputs["Base Color"])
    nt.links.new(noise.outputs["Fac"], bump.inputs["Height"])
    nt.links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
    return mat


def create_box(name, loc, scale, mat, col, bevel=0.0, rot=(0, 0, 0)):
    bpy.ops.mesh.primitive_cube_add(size=1.0, location=loc, rotation=rot)
    obj = bpy.context.active_object
    obj.name = name
    obj.scale = scale
    if bevel > 0:
        b = obj.modifiers.new("Bevel", 'BEVEL')
        b.width = bevel
        b.segments = 2
    obj.data.materials.append(mat)
    link_to_collection(obj, col)
    return obj


def create_sphere(name, loc, scale, mat, col, subsurf=1, rot=(0, 0, 0)):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=28, ring_count=18, radius=0.5, location=loc, rotation=rot)
    obj = bpy.context.active_object
    obj.name = name
    obj.scale = scale
    obj.data.materials.append(mat)
    set_smooth(obj)
    if subsurf > 0:
        add_subsurf(obj, subsurf)
    link_to_collection(obj, col)
    return obj


def create_loft_tube(name, points_radii, mat, col, segs=20, subsurf=2, cap_ends=True):
    """Creates a single continuous organic mesh lofted along 3D (pos, rx, ry) cross-sections."""
    bm = bmesh.new()
    rings = []
    for i, (pos, rx, ry) in enumerate(points_radii):
        p = Vector(pos)
        if i == 0:
            tangent = (Vector(points_radii[1][0]) - p).normalized()
        elif i == len(points_radii) - 1:
            tangent = (p - Vector(points_radii[i - 1][0])).normalized()
        else:
            tangent = (Vector(points_radii[i + 1][0]) - Vector(points_radii[i - 1][0])).normalized()

        ref = Vector((0, 1, 0)) if abs(tangent.y) < 0.9 else Vector((1, 0, 0))
        right = tangent.cross(ref).normalized()
        up = right.cross(tangent).normalized()

        ring = []
        for s in range(segs):
            a = (s / segs) * math.tau
            pt = p + right * (math.cos(a) * rx) + up * (math.sin(a) * ry)
            ring.append(bm.verts.new(pt))
        rings.append(ring)

    for i in range(len(rings) - 1):
        for s in range(segs):
            ns = (s + 1) % segs
            bm.faces.new((rings[i][s], rings[i][ns], rings[i + 1][ns], rings[i + 1][s]))
    if cap_ends:
        bm.faces.new(rings[0][::-1])
        bm.faces.new(rings[-1])

    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new(name, mesh)
    obj.data.materials.append(mat)
    set_smooth(obj)
    if subsurf > 0:
        add_subsurf(obj, subsurf)
    link_to_collection(obj, col)
    return obj


def create_lathe_profile(name, loc, profile_rx_ry_z, mat, col, segments=32, subsurf=2):
    """Revolves (rx, ry, z) cross-sections around Z for sculpted anatomical torsos and garments."""
    bm = bmesh.new()
    rings = []
    for rx, ry, z in profile_rx_ry_z:
        ring = []
        for s in range(segments):
            ang = (s / segments) * math.tau
            ring.append(bm.verts.new((math.cos(ang) * rx, math.sin(ang) * ry, z)))
        rings.append(ring)
    for i in range(len(rings) - 1):
        for s in range(segments):
            ns = (s + 1) % segments
            bm.faces.new((rings[i][s], rings[i][ns], rings[i + 1][ns], rings[i + 1][s]))
    bm.faces.new(rings[0][::-1])
    bm.faces.new(rings[-1])
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new(name, mesh)
    obj.location = loc
    obj.data.materials.append(mat)
    set_smooth(obj)
    if subsurf > 0:
        add_subsurf(obj, subsurf)
    link_to_collection(obj, col)
    return obj


def create_butterfly(name, pos, mat, col, scale=1.0, rot=(0, 0, 0)):
    """Creates a sculpted 3D crystal butterfly with tapered upper & lower wing silhouettes."""
    bm = bmesh.new()
    for sgn in (-1, 1):
        # Upper forewing
        v0 = bm.verts.new((0, 0, 0))
        v1 = bm.verts.new((0.042 * scale * sgn, 0.012 * scale, 0.030 * scale))
        v2 = bm.verts.new((0.048 * scale * sgn, 0.018 * scale, 0.004 * scale))
        v3 = bm.verts.new((0.012 * scale * sgn, 0.004 * scale, -0.006 * scale))
        bm.faces.new((v0, v1, v2, v3) if sgn > 0 else (v3, v2, v1, v0))
        # Lower hindwing
        w0 = bm.verts.new((0, 0, -0.004 * scale))
        w1 = bm.verts.new((0.032 * scale * sgn, 0.010 * scale, -0.010 * scale))
        w2 = bm.verts.new((0.022 * scale * sgn, 0.008 * scale, -0.032 * scale))
        w3 = bm.verts.new((0.005 * scale * sgn, 0.002 * scale, -0.020 * scale))
        bm.faces.new((w0, w1, w2, w3) if sgn > 0 else (w3, w2, w1, w0))
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new(name, mesh)
    obj.location = pos
    obj.rotation_euler = rot
    obj.data.materials.append(mat)
    set_smooth(obj)
    link_to_collection(obj, col)
    return obj


def build_training_room():
    col = ensure_collection("TrainingRoom")
    mats = {
        "floor": make_wood_floor_mat(),
        "wall": make_concrete_wall_mat(),
        "mat": make_pbr_mat("Mat_RubberMat", (0.025, 0.030, 0.042), roughness=0.86),
        "trim": make_pbr_mat("Mat_DarkTrim", (0.025, 0.030, 0.040), roughness=0.45, metallic=0.35),
        "steel": make_pbr_mat("Mat_Steel", (0.48, 0.52, 0.60), roughness=0.25, metallic=0.92),
        "leather": make_pbr_mat("Mat_OxbloodLeather", (0.085, 0.016, 0.020), roughness=0.42, coat=0.25),
        "gold": make_pbr_mat("Mat_GoldTrim", (0.85, 0.64, 0.20), roughness=0.24, metallic=0.92),
        "mirror": make_pbr_mat("Mat_WallMirror", (0.65, 0.72, 0.82), roughness=0.04, metallic=0.96),
        "led_cool": make_pbr_mat("Mat_LEDCool", (0.72, 0.86, 1.0), emission_color=(0.68, 0.85, 1.0), emission_strength=3.5),
        "led_warm": make_pbr_mat("Mat_LEDWarm", (1.0, 0.75, 0.42), emission_color=(1.0, 0.72, 0.38), emission_strength=3.5),
        "shrine_glow": make_pbr_mat("Mat_ShrineCrystal", (0.18, 0.92, 0.58), roughness=0.10, emission_color=(0.18, 0.92, 0.58), emission_strength=4.5),
        "term_glow": make_pbr_mat("Mat_ArchiveGlow", (0.95, 0.62, 0.14), roughness=0.2, emission_color=(0.95, 0.62, 0.14), emission_strength=3.0),
        "window_glass": make_pbr_mat("Mat_WindowSky", (0.10, 0.22, 0.45), roughness=0.06, emission_color=(0.14, 0.30, 0.58), emission_strength=1.8),
    }

    def add_wall_with_door(prefix, center_xy, span, h, thick, door_w, door_h, along_x):
        side = (span - door_w) * 0.5
        off = (door_w + side) * 0.5
        lintel_h = h - door_h
        s_scale = (side, thick, h) if along_x else (thick, side, h)
        l_scale = (door_w, thick, lintel_h) if along_x else (thick, door_w, lintel_h)
        ax = 1.0 if along_x else 0.0
        ay = 0.0 if along_x else 1.0
        cx, cy = center_xy
        create_box(f"{prefix}_SegA", (cx - ax*off, cy - ay*off, h*0.5), s_scale, mats["wall"], col)
        create_box(f"{prefix}_SegB", (cx + ax*off, cy + ay*off, h*0.5), s_scale, mats["wall"], col)
        create_box(f"{prefix}_Lintel", (cx, cy, door_h + lintel_h*0.5), l_scale, mats["wall"], col)

    # Central Hall Floor, Rubber Mat & Ceiling (11.4 x 11.4 x 4.1m)
    create_box("Room_Floor", (0, 0, -0.1), (11.4, 11.4, 0.2), mats["floor"], col)
    create_box("Room_TrainingMat", (0, 0.8, 0.015), (5.0, 5.0, 0.03), mats["mat"], col, bevel=0.012)
    create_box("Room_Ceiling", (0, 0, 4.15), (11.4, 11.4, 0.2), mats["wall"], col)

    create_box("Wall_South", (0, -5.6, 2.05), (11.4, 0.24, 4.1), mats["wall"], col)
    add_wall_with_door("Door_North", (0, 5.6), 11.4, 4.1, 0.24, 2.6, 2.8, True)
    add_wall_with_door("Door_West",  (-5.6, 0), 11.4, 4.1, 0.24, 2.6, 2.8, False)
    add_wall_with_door("Door_East",  (5.6, 0), 11.4, 4.1, 0.24, 2.6, 2.8, False)

    # --- Western Arcane Study (-13.2..-5.6, -5.0..5.0) ---
    create_box("Study_Floor", (-9.4, 0, -0.1), (7.6, 10.0, 0.2), mats["mat"], col)
    create_box("Study_Ceil",  (-9.4, 0, 4.15), (7.6, 10.0, 0.2), mats["wall"], col)
    create_box("Study_WestWall",  (-13.2, 0, 2.05), (0.24, 10.0, 4.1), mats["wall"], col)
    create_box("Study_NorthWall", (-9.4, 5.0, 2.05), (7.6, 0.24, 4.1), mats["wall"], col)
    create_box("Study_SouthWall", (-9.4, -5.0, 2.05), (7.6, 0.24, 4.1), mats["wall"], col)
    create_box("Study_Bookshelf", (-9.6, -4.2, 1.2), (2.8, 0.55, 2.4), mats["trim"], col, bevel=0.02)

    # --- Eastern Private Suite (+5.6..+13.2, -5.0..5.0) ---
    create_box("Suite_Floor", (9.4, 0, -0.1), (7.6, 10.0, 0.2), mats["floor"], col)
    create_box("Suite_Ceil",  (9.4, 0, 4.15), (7.6, 10.0, 0.2), mats["wall"], col)
    create_box("Suite_EastWall",  (13.2, 0, 2.05), (0.24, 10.0, 4.1), mats["wall"], col)
    create_box("Suite_NorthWall", (9.4, 5.0, 2.05), (7.6, 0.24, 4.1), mats["wall"], col)
    create_box("Suite_SouthWall", (9.4, -5.0, 2.05), (7.6, 0.24, 4.1), mats["wall"], col)
    create_box("Suite_BedFrame",  (10.5, 1.8, 0.28), (2.2, 2.6, 0.56), mats["trim"], col, bevel=0.03)
    create_box("Suite_Mattress",  (10.5, 1.8, 0.58), (2.05, 2.45, 0.18), mats["leather"], col, bevel=0.03)
    create_box("Suite_WeaponRack",(9.2, -4.2, 1.1), (2.4, 0.45, 2.2), mats["trim"], col)
    create_box("Suite_ElixirBar", (12.2, -1.8, 0.55), (0.85, 2.2, 1.1), mats["trim"], col)

    # --- Northern Syndicate Alcove (-5.6..5.6, +5.6..+12.6) ---
    create_box("North_Floor", (0, 9.1, -0.1), (11.4, 7.0, 0.2), mats["mat"], col)
    create_box("North_Ceil",  (0, 9.1, 4.15), (11.4, 7.0, 0.2), mats["wall"], col)
    create_box("North_BackWall", (0, 12.6, 2.05), (11.4, 0.24, 4.1), mats["wall"], col)
    create_box("North_WestWall", (-5.6, 9.1, 2.05), (0.24, 7.0, 4.1), mats["wall"], col)
    create_box("North_EastWall", ( 5.6, 9.1, 2.05), (0.24, 7.0, 4.1), mats["wall"], col)
    create_box("North_Safe",     (3.4, 11.4, 0.75), (1.2, 0.9, 1.5), mats["steel"], col, bevel=0.03)

    # Baseboard Molding & Pilasters
    create_box("Baseboard_N", (0, 5.46, 0.10), (11.2, 0.06, 0.20), mats["trim"], col)
    create_box("Baseboard_W", (-5.46, 0, 0.10), (0.06, 11.2, 0.20), mats["trim"], col)
    create_box("Baseboard_E", (5.46, 0, 0.10), (0.06, 11.2, 0.20), mats["trim"], col)
    for px in (-3.2, 3.2):
        create_box(f"Pilaster_{px}", (px, 5.42, 2.05), (0.42, 0.34, 4.1), mats["trim"], col, bevel=0.02)
    for bz in (-2.0, 2.0):
        create_box(f"CeilingBeam_{bz}", (0, bz, 3.92), (11.0, 0.34, 0.28), mats["trim"], col)

    # Training Mirror beside North Door + Dumbbell Rack
    create_box("Wall_MirrorFrame", (-3.4, 5.44, 1.45), (3.4, 0.06, 2.3), mats["trim"], col, bevel=0.015)
    create_box("Wall_MirrorGlass", (-3.4, 5.41, 1.45), (3.2, 0.02, 2.1), mats["mirror"], col)

    # LED Ceiling Strips
    create_box("LED_Main", (0, 0, 4.02), (3.4, 0.32, 0.06), mats["led_cool"], col)
    create_box("LED_BagCorner", (-2.6, 1.4, 4.02), (1.1, 0.22, 0.06), mats["led_warm"], col)

    # Suspended 3D Heavy Punching Bag (at X=-2.2, Y=1.4)
    bx, by = -2.2, 1.4
    create_box("Bag_CeilingBracket", (bx, by, 3.98), (0.36, 0.36, 0.12), mats["steel"], col, bevel=0.02)
    create_loft_tube("Bag_Chain", [((bx, by, 3.92), 0.02, 0.02), ((bx, by, 2.84), 0.02, 0.02)], mats["steel"], col, segs=12, subsurf=0)
    bag_profile = [
        (0.01, 0.01, 0.0), (0.20, 0.20, 0.06), (0.29, 0.29, 0.22), (0.30, 0.30, 0.72),
        (0.29, 0.29, 1.22), (0.20, 0.20, 1.38), (0.01, 0.01, 1.44)
    ]
    create_lathe_profile("PunchingBag_Body", (bx, by, 1.40), bag_profile, mats["leather"], col)
    create_loft_tube("Bag_GoldBandTop", [((bx, by, 2.64), 0.302, 0.302), ((bx, by, 2.72), 0.302, 0.302)], mats["gold"], col, segs=28, subsurf=0, cap_ends=False)
    create_loft_tube("Bag_GoldBandBot", [((bx, by, 1.60), 0.302, 0.302), ((bx, by, 1.68), 0.302, 0.302)], mats["gold"], col, segs=28, subsurf=0, cap_ends=False)

    # Weight Bench & Dumbbells (visible in room overview)
    create_box("Bench_Pad", (2.0, -0.8, 0.45), (0.48, 1.35, 0.12), mats["mat"], col, bevel=0.02)
    create_box("Bench_LegsA", (2.0, -1.3, 0.22), (0.38, 0.08, 0.42), mats["steel"], col)
    create_box("Bench_LegsB", (2.0, -0.3, 0.22), (0.38, 0.08, 0.42), mats["steel"], col)

    # Cultivation Shrine & Archive Terminal in Western Arcane Study
    create_box("Shrine_Base", (-9.6, 2.6, 0.22), (1.5, 1.5, 0.44), mats["trim"], col, bevel=0.03)
    create_box("Shrine_Top", (-9.6, 2.6, 0.55), (1.0, 1.0, 0.22), mats["shrine_glow"], col)
    create_sphere("Shrine_Crystal", (-9.6, 2.6, 1.25), (0.28, 0.28, 0.52), mats["shrine_glow"], col, subsurf=0)

    create_box("Archive_Kiosk", (-12.2, -0.4, 0.65), (0.72, 1.1, 1.3), mats["trim"], col, bevel=0.02)
    create_box("Archive_Screen", (-11.82, -0.4, 1.05), (0.04, 0.84, 0.46), mats["term_glow"], col)

    # Moody RDR2-Inspired Multi-Point Indoor Lighting
    def add_light(name, ltype, loc, color, energy, radius=0.4, rot=(0, 0, 0)):
        ld = bpy.data.lights.new(name=name, type=ltype)
        ld.color = color
        ld.energy = energy
        if ltype == 'POINT':
            ld.shadow_soft_size = radius
        elif ltype == 'AREA':
            ld.size = radius
        lo = bpy.data.objects.new(name=name, object_data=ld)
        lo.location = loc
        lo.rotation_euler = rot
        lo.visible_glossy = False
        link_to_collection(lo, col)
        return lo

    add_light("Light_OverheadKey", 'AREA', (0.0, 0.0, 3.85), (0.78, 0.88, 1.0), 110.0, 2.2)
    add_light("Light_WarmBagLamp", 'POINT', (-2.2, 1.4, 3.35), (1.0, 0.70, 0.40), 145.0, 0.35)
    add_light("Light_StudyArcane", 'AREA', (-9.4, 0.0, 3.65), (0.30, 0.88, 0.92), 140.0, 2.0)
    add_light("Light_SuiteWarm",   'AREA', (9.4, 0.0, 3.65),  (1.0, 0.72, 0.44), 140.0, 2.0)
    add_light("Light_NorthCrime",  'AREA', (0.0, 9.1, 3.65),  (0.95, 0.30, 0.28), 140.0, 2.0)
    add_light("Light_VesperaKey", 'AREA', (-0.35, 0.15, 2.05), (0.85, 0.92, 1.0), 55.0, 1.1, rot=(math.radians(68), 0, math.radians(-22)))
    add_light("Light_VesperaRim", 'POINT', (0.75, 2.0, 2.05), (0.28, 0.68, 1.0), 130.0, 0.28)


def build_vespera_vance():
    """Builds a continuous-lofted, natural-proportioned 3D Vespera Vance matching the sapphire-butterfly art."""
    col = ensure_collection("VesperaVance")
    vx, vy = 0.2, 1.1

    skin_mat = make_pbr_mat("Mat_VesperaSkin_SSS", (0.94, 0.78, 0.74), roughness=0.40, subsurface=0.42)
    hair_mat = make_pbr_mat("Mat_VesperaHair", (0.015, 0.028, 0.065), roughness=0.28, coat=0.4)
    hair_sheen_mat = make_pbr_mat("Mat_VesperaHairHighlight", (0.14, 0.26, 0.48), roughness=0.24, coat=0.5)
    dress_mat = make_pbr_mat("Mat_VesperaHalterDress", (0.025, 0.065, 0.18), roughness=0.32, coat=0.25)
    sheer_mat = make_pbr_mat("Mat_VesperaSheerAzure", (0.10, 0.34, 0.72), roughness=0.18, alpha=0.72, emission_color=(0.06, 0.24, 0.58), emission_strength=0.25)
    iris_mat = make_pbr_mat("Mat_VesperaSapphireIris", (0.06, 0.42, 0.98), roughness=0.04, coat=0.95, emission_color=(0.10, 0.48, 1.0), emission_strength=0.9)
    sclera_mat = make_pbr_mat("Mat_VesperaSclera", (0.98, 0.97, 0.97), roughness=0.10)
    pupil_mat = make_pbr_mat("Mat_VesperaPupil", (0.01, 0.01, 0.03), roughness=0.05)
    lash_mat = make_pbr_mat("Mat_VesperaLashes", (0.02, 0.02, 0.04), roughness=0.35)
    lips_mat = make_pbr_mat("Mat_VesperaLips", (0.68, 0.20, 0.26), roughness=0.26, subsurface=0.25)
    crystal_mat = make_pbr_mat("Mat_CrystalButterfly", (0.14, 0.56, 1.0), roughness=0.06, metallic=0.1, emission_color=(0.16, 0.62, 1.0), emission_strength=4.2, alpha=0.90)
    silver_mat = make_pbr_mat("Mat_SilverJewelry", (0.84, 0.90, 0.98), roughness=0.15, metallic=0.95)

    # Humanoid Armature
    arm_data = bpy.data.armatures.new("Vespera_Armature")
    arm_obj = bpy.data.objects.new("Vespera_Armature", arm_data)
    arm_obj.location = (vx, vy, 0.0)
    link_to_collection(arm_obj, col)
    bpy.context.view_layer.objects.active = arm_obj
    bpy.ops.object.mode_set(mode='EDIT')

    def add_bone(name, head, tail, parent=None):
        b = arm_data.edit_bones.new(name)
        b.head = head
        b.tail = tail
        if parent:
            b.parent = parent
        return b

    b_hips  = add_bone("Hips",  (0, 0, 0.88), (0, 0, 0.98))
    b_spine = add_bone("Spine", (0, 0, 0.98), (0, 0, 1.18), b_hips)
    b_chest = add_bone("Chest", (0, 0, 1.18), (0, 0, 1.38), b_spine)
    b_neck  = add_bone("Neck",  (0, 0, 1.38), (0, 0, 1.48), b_chest)
    add_bone("Head", (0, 0, 1.48), (0, 0, 1.70), b_neck)
    for side, sgn in (("L", 1), ("R", -1)):
        b_ua = add_bone(f"UpperArm.{side}", (0.16*sgn, 0, 1.34), (0.21*sgn, -0.02, 1.10), b_chest)
        b_fa = add_bone(f"Forearm.{side}",  (0.21*sgn, -0.02, 1.10), (0.20*sgn, -0.07, 0.86), b_ua)
        add_bone(f"Hand.{side}",            (0.20*sgn, -0.07, 0.86), (0.19*sgn, -0.09, 0.74), b_fa)
        b_th = add_bone(f"Thigh.{side}",    (0.09*sgn, 0, 0.88), (0.09*sgn, 0, 0.48), b_hips)
        add_bone(f"Shin.{side}",            (0.09*sgn, 0, 0.48), (0.08*sgn, 0, 0.08), b_th)
    bpy.ops.object.mode_set(mode='OBJECT')

    parts = []
    def reg(obj):
        parts.append(obj)
        return obj

    # 1. Anatomical Legs (8-Head Canon, Q-angle taper, Quad -> Knee -> Gastrocnemius Calf S-Curve -> Ankle)
    # Natural Contrapposto: Right leg (-1) engaged & straight bearing weight; Left leg (+1) relaxed slightly forward
    leg_specs = [
        # (sgn, hipX, kneeX, kneeY, ankleX, ankleY)
        (-1, -0.095, -0.068, -0.015, -0.055,  0.00),   # Engaged straight weight-bearing leg
        ( 1,  0.098,  0.088, -0.065,  0.105, -0.02),   # Relaxed free leg stepped softly forward
    ]
    for sgn, hx, kx, ky, ax, ay in leg_specs:
        leg_pts = [
            ((vx + hx, vy + 0.005, 0.88),  0.078, 0.082),  # Greater Trochanter / upper thigh
            ((vx + (hx+kx)*0.5, vy - 0.022, 0.68), 0.064, 0.068), # Quad sweep (vastus lateralis/medialis)
            ((vx + kx, vy + ky, 0.45),     0.044, 0.046),  # Planar knee / patella
            ((vx + (kx+ax)*0.5, vy + ky*0.5 + 0.026, 0.31), 0.048, 0.054), # Posterior gastrocnemius calf belly
            ((vx + ax, vy + ay + 0.010, 0.14), 0.029, 0.032), # Achilles narrow (3 fingers above heel)
            ((vx + ax, vy + ay, 0.07),     0.028, 0.031),  # Malleolus ankle
        ]
        reg(create_loft_tube(f"Vesp_Leg_{sgn}", leg_pts, skin_mat, col))
        reg(create_sphere(f"Vesp_Heel_{sgn}", (vx + ax, vy + ay - 0.038, 0.038), (0.064, 0.165, 0.052), dress_mat, col))

    # 2. Female Hourglass Torso (1.65 H.U. shoulders, WHR=0.72, Trochanter widest hips, Anterior Pelvic Tilt & Contrapposto)
    # 1.0 H.U. = 0.215m -> Waist at 0.625H (1.07m), Chest at 0.75H (1.28m), Suprasternal notch at 0.833H (1.42m)
    skin_torso = [
        (0.162, 0.112, 0.86),  # Greater trochanters (widest hip point)
        (0.148, 0.106, 0.94),  # Upper iliac crest
        (0.106, 0.080, 1.06),  # Narrowest waist (WHR ~0.68-0.72)
        (0.122, 0.095, 1.15),  # Lower ribcage / 10th rib
        (0.146, 0.118, 1.26),  # Bust / pectoral level (0.75H)
        (0.156, 0.102, 1.34),  # Upper chest / deltoid root (1.65 H.U. shoulders)
        (0.110, 0.070, 1.38),  # Suprasternal transition
        (0.046, 0.045, 1.41),  # Neck base
        (0.042, 0.044, 1.48),  # Upper neck
    ]
    reg(create_lathe_profile("Vesp_UpperSkinTorso", (vx, vy, 0.0), skin_torso, skin_mat, col))

    # S-Curved Clavicles from suprasternal notch to acromion tip (subtle surface landmark)
    for sgn in (-1, 1):
        clav_pts = [
            ((vx + 0.015*sgn, vy - 0.048, 1.39), 0.010, 0.008),
            ((vx + 0.080*sgn, vy - 0.042, 1.395),0.009, 0.007),
            ((vx + 0.145*sgn, vy - 0.010, 1.375),0.010, 0.008),
        ]
        reg(create_loft_tube(f"Vesp_Clavicle_{sgn}", clav_pts, skin_mat, col, segs=10, subsurf=1))

    gown_profile = [
        (0.305, 0.245, 0.10), (0.250, 0.195, 0.36), (0.192, 0.150, 0.68),
        (0.168, 0.118, 0.87), (0.112, 0.086, 1.06), (0.150, 0.124, 1.25),
        (0.132, 0.098, 1.30), (0.060, 0.056, 1.32)
    ]
    reg(create_lathe_profile("Vesp_HalterGown", (vx, vy, 0.0), gown_profile, dress_mat, col))
    collar_profile = [(0.053, 0.053, 1.38), (0.050, 0.050, 1.43), (0.047, 0.047, 1.44)]
    reg(create_lathe_profile("Vesp_HalterCollar", (vx, vy, 0.0), collar_profile, dress_mat, col))
    for sgn in (-1, 1):
        reg(create_loft_tube(f"Vesp_HalterStrap_{sgn}", [((vx + 0.065*sgn, vy - 0.078, 1.29), 0.010, 0.006), ((vx + 0.036*sgn, vy - 0.046, 1.40), 0.010, 0.006)], dress_mat, col, segs=10, subsurf=1))
    reg(create_sphere("Vesp_CollarBrooch", (vx, vy - 0.056, 1.405), (0.026, 0.015, 0.038), crystal_mat, col, subsurf=1))

    # 3. Upper Limbs (3.5 H.U. total reach -> fingertips at mid-thigh ~0.68m, deltoid->bicep->elbow->forearm taper->wrist)
    # Contrapposto shoulder tilt: Left (+1) slightly higher, Right (-1) slightly relaxed lower
    for sgn, shZ in ((-1, 1.355), (1, 1.375)):
        arm_pts = [
            ((vx + 0.155*sgn, vy, shZ),                0.044, 0.044), # Acromion / deltoid cap
            ((vx + 0.185*sgn, vy - 0.008, shZ - 0.12), 0.037, 0.038), # Mid humerus (deltoid insertion)
            ((vx + 0.205*sgn, vy + 0.010, shZ - 0.27), 0.030, 0.031), # Elbow (olecranon)
            ((vx + 0.212*sgn, vy - 0.018, shZ - 0.37), 0.033, 0.031), # Proximal forearm (brachioradialis)
            ((vx + 0.202*sgn, vy - 0.052, shZ - 0.51), 0.020, 0.018), # Distal wrist (ulnar head)
            ((vx + 0.195*sgn, vy - 0.070, shZ - 0.64), 0.023, 0.012), # Arched hand reaching mid-thigh
        ]
        reg(create_loft_tube(f"Vesp_Arm_{sgn}", arm_pts, skin_mat, col))
        sleeve_pts = [
            ((vx + 0.182*sgn, vy + 0.01, shZ - 0.08), 0.028, 0.028),
            ((vx + 0.238*sgn, vy + 0.04, shZ - 0.30), 0.062, 0.052),
            ((vx + 0.268*sgn, vy + 0.06, shZ - 0.56), 0.088, 0.064),
        ]
        reg(create_loft_tube(f"Vesp_SheerSleeve_{sgn}", sleeve_pts, sheer_mat, col, cap_ends=False))

    # 4. Sculpted Head (H=0.215m, W=0.7 H.U.=0.15m, D=0.9 H.U.=0.194m, 5-Eye Width Rule, Facial Thirds)
    hy = 1.57
    head_profile = [
        (0.020, 0.018, hy - 0.105), # Chin (base of lower third)
        (0.054, 0.062, hy - 0.072), # Tapered female jawline
        (0.073, 0.084, hy - 0.020), # Zygomatic arch (widest face)
        (0.076, 0.090, hy + 0.032), # Parietal / brow line
        (0.068, 0.082, hy + 0.080), # Rounded female frontal eminence
        (0.024, 0.028, hy + 0.105)  # Crown
    ]
    reg(create_lathe_profile("Vesp_Head", (vx, vy - 0.008, 0.0), head_profile, skin_mat, col))
    reg(create_sphere("Vesp_Nose", (vx, vy - 0.096, hy - 0.016), (0.015, 0.022, 0.036), skin_mat, col, subsurf=1))
    reg(create_sphere("Vesp_Lips", (vx, vy - 0.085, hy - 0.056), (0.035, 0.017, 0.012), lips_mat, col, subsurf=1))

    # Forehead silver-sapphire teardrop pendant
    reg(create_sphere("Vesp_ForeheadPendant", (vx, vy - 0.093, hy + 0.044), (0.010, 0.006, 0.022), silver_mat, col, subsurf=1))
    reg(create_sphere("Vesp_ForeheadGem", (vx, vy - 0.095, hy + 0.038), (0.007, 0.006, 0.011), crystal_mat, col, subsurf=1))

    # 5-Eye Width Rule: eye width ~0.028m, spacing ~0.028m -> center offset = 0.028m
    for sgn in (-1, 1):
        ex = vx + 0.028 * sgn
        reg(create_sphere(f"Vesp_Sclera_{sgn}", (ex, vy - 0.083, hy + 0.005), (0.025, 0.014, 0.016), sclera_mat, col, subsurf=1))
        reg(create_sphere(f"Vesp_Iris_{sgn}",   (ex, vy - 0.089, hy + 0.005), (0.014, 0.008, 0.014), iris_mat, col, subsurf=1))
        reg(create_sphere(f"Vesp_Pupil_{sgn}",  (ex, vy - 0.092, hy + 0.005), (0.006, 0.004, 0.006), pupil_mat, col, subsurf=0))
        reg(create_loft_tube(f"Vesp_Lash_{sgn}", [((ex - 0.013*sgn, vy - 0.088, hy + 0.009), 0.0024, 0.0024), ((ex, vy - 0.092, hy + 0.014), 0.0028, 0.0028), ((ex + 0.014*sgn, vy - 0.086, hy + 0.009), 0.0018, 0.0018)], lash_mat, col, segs=8, subsurf=1))
        reg(create_loft_tube(f"Vesp_Brow_{sgn}", [((ex - 0.013*sgn, vy - 0.088, hy + 0.024), 0.002, 0.002), ((ex, vy - 0.091, hy + 0.028), 0.0022, 0.0022), ((ex + 0.014*sgn, vy - 0.085, hy + 0.024), 0.0016, 0.0016)], hair_mat, col, segs=8, subsurf=1))

        # Ears span brow-to-nose-base -> Chandelier earrings below earlobes
        reg(create_loft_tube(f"Vesp_Earring_{sgn}", [((vx + 0.076*sgn, vy - 0.01, hy - 0.02), 0.004, 0.004), ((vx + 0.082*sgn, vy - 0.01, hy - 0.11), 0.002, 0.002)], silver_mat, col, segs=8, subsurf=0))
        reg(create_sphere(f"Vesp_EarringGem_{sgn}", (vx + 0.079*sgn, vy - 0.01, hy - 0.065), (0.014, 0.014, 0.022), crystal_mat, col, subsurf=1))

    # 5. Swept Layered Midnight-Blue Hair + Wispy Bangs + Backlit Flowing Locks
    reg(create_sphere("Vesp_HairCap", (vx, vy + 0.008, hy + 0.022), (0.178, 0.195, 0.210), hair_mat, col, subsurf=2))
    # Swept forehead bangs & framing curved locks
    for sgn in (-1, 1):
        bang_pts = [
            ((vx, vy - 0.05, hy + 0.095),             0.025, 0.018),
            ((vx + 0.055*sgn, vy - 0.085, hy + 0.065),0.028, 0.018),
            ((vx + 0.088*sgn, vy - 0.065, hy - 0.02), 0.026, 0.020),
            ((vx + 0.105*sgn, vy - 0.04, hy - 0.18),  0.020, 0.016),
            ((vx + 0.125*sgn, vy + 0.01, hy - 0.34),  0.009, 0.008),
        ]
        reg(create_loft_tube(f"Vesp_FramingHair_{sgn}", bang_pts, hair_mat, col))

    # Long flowing midnight-blue/silver-backlit hair curtain behind shoulders
    hair_back = [
        (0.24, 0.09, 0.68), (0.21, 0.08, 1.05), (0.16, 0.07, 1.38), (0.09, 0.06, 1.62)
    ]
    reg(create_lathe_profile("Vesp_HairBackCurtain", (vx, vy + 0.11, 0.0), hair_back, hair_sheen_mat, col))

    # 6. Sculpted Glowing Blue Crystal Butterfly Hair Clip & Orbiting Butterflies
    reg(create_butterfly("Vesp_HairButterfly", (vx + 0.095, vy - 0.025, hy + 0.065), crystal_mat, col, scale=1.25, rot=(0.2, 0.3, -0.5)))
    for idx, (ox, oy, oz, rz) in enumerate([(-0.46, -0.22, 1.44, 0.4), (0.42, 0.16, 1.60, -0.5), (-0.34, 0.25, 1.02, 0.8)]):
        reg(create_butterfly(f"Vesp_OrbitButterfly_{idx}", (vx + ox, vy + oy, oz), crystal_mat, col, scale=0.9, rot=(0.3, 0.2, rz)))

    for obj in parts:
        obj.parent = arm_obj


def build_companion_npc(npc_name, loc, coat_col, trim_col, hair_col, build_scale=1.0):
    """Builds a male NPC with 8-head anatomical proportions, 1:1.18 hip-to-shoulder wedge, and contrapposto."""
    col = ensure_collection(npc_name)
    nx, ny = loc
    skin_m = make_pbr_mat(f"Mat_{npc_name}_Skin", (0.85, 0.68, 0.62), roughness=0.45, subsurface=0.35)
    coat_m = make_pbr_mat(f"Mat_{npc_name}_Coat", coat_col, roughness=0.55)
    trim_m = make_pbr_mat(f"Mat_{npc_name}_Trim", trim_col, roughness=0.25, emission_color=trim_col, emission_strength=1.2)
    hair_m = make_pbr_mat(f"Mat_{npc_name}_Hair", hair_col, roughness=0.35)

    # Male inverted-trapezoid torso (narrower pelvis -> muscular ribcage/pectorals -> broad shoulders)
    male_torso = [
        (0.155*build_scale, 0.110, 0.88), # Greater trochanter / pelvis
        (0.145*build_scale, 0.105, 1.05), # Male waist
        (0.185*build_scale, 0.130, 1.24), # Pectorals / broad ribcage
        (0.205*build_scale, 0.125, 1.36), # Broad male shoulders (2.1-2.25 H.U.)
        (0.065, 0.062, 1.44),             # Strong neck
    ]
    create_lathe_profile(f"{npc_name}_Torso", (nx, ny, 0.0), male_torso, coat_m, col)

    # Sculpted jawline male head (stronger brow ridge, squarer jaw)
    hy = 1.62
    male_head = [
        (0.036, 0.032, hy - 0.105),
        (0.070, 0.075, hy - 0.065),
        (0.082, 0.092, hy - 0.015),
        (0.086, 0.096, hy + 0.040),
        (0.074, 0.085, hy + 0.088),
        (0.028, 0.032, hy + 0.112),
    ]
    create_lathe_profile(f"{npc_name}_Head", (nx, ny - 0.006, 0.0), male_head, skin_m, col)
    create_sphere(f"{npc_name}_Hair", (nx, ny + 0.01, hy + 0.035), (0.185, 0.205, 0.19), hair_m, col, subsurf=1)
    create_box(f"{npc_name}_Trim", (nx, ny - 0.13, 1.24), (0.10, 0.03, 0.22), trim_m, col)

    # Anatomical male legs (quad -> knee -> gastrocnemius calf -> ankle) in contrapposto
    for sgn, ky in ((-1, -0.01), (1, -0.06)):
        leg_pts = [
            ((nx + 0.105*sgn*build_scale, ny, 0.88),               0.088*build_scale, 0.090*build_scale),
            ((nx + 0.102*sgn*build_scale, ny - 0.015, 0.68),       0.074*build_scale, 0.076*build_scale),
            ((nx + 0.098*sgn*build_scale, ny + ky, 0.45),          0.054*build_scale, 0.056*build_scale),
            ((nx + 0.095*sgn*build_scale, ny + ky*0.5 + 0.02, 0.29),0.058*build_scale, 0.062*build_scale),
            ((nx + 0.092*sgn*build_scale, ny, 0.07),               0.038, 0.042),
        ]
        create_loft_tube(f"{npc_name}_Leg_{sgn}", leg_pts, coat_m, col)
        arm_pts = [
            ((nx + 0.205*sgn*build_scale, ny, 1.34),         0.055*build_scale, 0.055*build_scale),
            ((nx + 0.238*sgn*build_scale, ny - 0.01, 1.18),  0.048*build_scale, 0.048*build_scale),
            ((nx + 0.245*sgn*build_scale, ny + 0.01, 1.05),  0.040*build_scale, 0.040*build_scale),
            ((nx + 0.242*sgn*build_scale, ny - 0.03, 0.92),  0.042*build_scale, 0.040*build_scale),
            ((nx + 0.232*sgn*build_scale, ny - 0.06, 0.78),  0.028*build_scale, 0.024*build_scale),
        ]
        create_loft_tube(f"{npc_name}_Arm_{sgn}", arm_pts, coat_m, col)


def setup_render_and_cameras():
    scene = bpy.context.scene
    scene.render.engine = 'CYCLES'
    scene.cycles.device = 'CPU'
    scene.cycles.samples = 28
    scene.cycles.use_denoising = True
    scene.render.resolution_x = 800
    scene.render.resolution_y = 540
    scene.view_settings.view_transform = 'AgX' if 'AgX' in [i.identifier for i in scene.view_settings.bl_rna.properties['view_transform'].enum_items] else 'Filmic'

    world = bpy.data.worlds.new("NightUrbanWorld")
    scene.world = world
    world.use_nodes = True
    bg = world.node_tree.nodes.get("Background")
    if bg:
        bg.inputs["Color"].default_value = (0.015, 0.025, 0.05, 1.0)
        bg.inputs["Strength"].default_value = 0.45

    def render_cam(name, loc, target, out_path, lens=42.0):
        cam_data = bpy.data.cameras.new(name)
        cam_data.lens = lens
        cam_obj = bpy.data.objects.new(name, cam_data)
        bpy.context.scene.collection.objects.link(cam_obj)
        cam_obj.location = loc
        direction = Vector(target) - Vector(loc)
        cam_obj.rotation_euler = direction.to_track_quat('-Z', 'Y').to_euler()
        scene.camera = cam_obj
        scene.render.filepath = out_path
        print(f"RENDERING: {out_path}", flush=True)
        bpy.ops.render.render(write_still=True)

    render_cam("Cam_VesperaClose", (-0.30, -0.95, 1.22), (0.20, 1.10, 1.05), os.path.join(ARTIFACT_DIR, "vespera_blender_render.png"), lens=44.0)
    render_cam("Cam_RoomOverview", (3.80, -4.30, 2.25), (-0.40, 1.60, 1.25), os.path.join(ARTIFACT_DIR, "room_blender_render.png"), lens=32.0)


def export_assets():
    os.makedirs(os.path.join(WORKSPACE_DIR, "Content", "Blender"), exist_ok=True)
    os.makedirs(os.path.join(WORKSPACE_DIR, "Content", "Models"), exist_ok=True)

    blend_path = os.path.join(WORKSPACE_DIR, "Content", "Blender", "ModernAwakening_DemoScene.blend")
    bpy.ops.wm.save_as_mainfile(filepath=blend_path)

    def select_collection(col_name):
        bpy.ops.object.select_all(action='DESELECT')
        col = bpy.data.collections.get(col_name)
        if col:
            for obj in col.objects:
                obj.select_set(True)

    select_collection("VesperaVance")
    bpy.ops.export_scene.fbx(
        filepath=os.path.join(WORKSPACE_DIR, "Content", "Models", "VesperaVance.fbx"),
        use_selection=True,
        apply_scale_options='FBX_SCALE_UNITS'
    )

    select_collection("TrainingRoom")
    bpy.ops.export_scene.fbx(
        filepath=os.path.join(WORKSPACE_DIR, "Content", "Models", "DemoTrainingRoom.fbx"),
        use_selection=True,
        apply_scale_options='FBX_SCALE_UNITS'
    )

    bpy.ops.export_scene.gltf(
        filepath=os.path.join(WORKSPACE_DIR, "Content", "Models", "DemoScene.glb"),
        export_format='GLB'
    )


def main():
    clear_scene()
    build_training_room()
    build_vespera_vance()
    build_companion_npc("KaelenThorne", (-9.4, 0.8), (0.12, 0.16, 0.25), (0.45, 0.22, 0.85), (0.65, 0.68, 0.74), 1.0)
    build_companion_npc("JaxMercer",    (1.2, 9.4),  (0.45, 0.08, 0.10), (0.85, 0.25, 0.20), (0.08, 0.08, 0.10), 1.15)
    export_assets()
    setup_render_and_cameras()
    print("BLENDER_BUILD_SUCCESS", flush=True)


if __name__ == "__main__":
    main()
