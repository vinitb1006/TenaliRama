"""Build the Chapter 1 level blockout inside the UE5 editor.

Run with:  Tools > Execute Python Script (or the Output Log python REPL):
    import tools_runner; ...  or directly via file:
    py "Tools/build_chapter1_level.py"

Creates /Game/Maps/Chapter1_Vijayanagara with:
  - sun, sky, fog and a ground plane
  - the Great Gate, the Great Bazaar (stalls) and the Palace blockout
  - quest trigger volumes (GatesReached, PalaceCourtyard, prologue title)
  - all Chapter 1 NPCs wired to their dialogue conversations
  - navmesh bounds so NPCs can wander

NOTE: This is a gameplay BLOCKOUT. Visual polish comes from replacing the
blockout meshes with Megascans/kits via docs/ASSETS.md - the gameplay
logic does not change when you do.
"""

import unreal

MAP_PATH = "/Game/Maps/Chapter1_Vijayanagara"

WALL_MESH = "/Engine/BasicShapes/Cube.Cube"
PLANE_MESH = "/Engine/BasicShapes/Plane.Plane"


def load_static_mesh(path):
    return unreal.load_asset(path)


def spawn_static(name, location, rotation, scale, mesh):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.StaticMeshActor, location, rotation)
    actor.set_actor_label(name)
    actor.static_mesh_component.set_static_mesh(mesh)
    actor.set_actor_scale3d(scale)
    return actor


def spawn_npc(name, conversation_id, display_name, location, wander_radius=400.0):
    npc_class = unreal.load_class(None, "/Script/TenaliRamaWit.TenaliRamaNPC")
    npc = unreal.EditorLevelLibrary.spawn_actor_from_class(npc_class, location)
    npc.set_actor_label(name)
    npc.set_editor_property("conversation_id", conversation_id)
    npc.set_editor_property("display_name", unreal.Text(display_name))
    npc.set_editor_property("wander_radius", wander_radius)
    return npc


def spawn_trigger(name, tag, location, extent, title=""):
    trigger_class = unreal.load_class(None, "/Script/TenaliRamaWit.TRQuestTrigger")
    trigger = unreal.EditorLevelLibrary.spawn_actor_from_class(trigger_class, location)
    trigger.set_actor_label(name)
    trigger.set_editor_property("trigger_tag", tag)
    trigger.set_editor_property("box_extent", unreal.Vector(extent[0], extent[1], extent[2]))
    if title:
        trigger.set_editor_property("location_title", unreal.Text(title))
    return trigger


def build():
    if not unreal.EditorLevelLibrary.new_level(MAP_PATH):
        unreal.log_warning("Chapter1 build: could not create map (it may already exist). Opening it instead.")
        unreal.EditorLevelLibrary.load_level(MAP_PATH)

    world = unreal.EditorLevelLibrary.get_editor_world()
    cube = load_static_mesh(WALL_MESH)
    plane = load_static_mesh(PLANE_MESH)

    # --- Lighting & atmosphere -------------------------------------------------
    sun = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.DirectionalLight, unreal.Vector(0, 0, 4000))
    sun.set_actor_label("Sun")
    sun.set_actor_rotation(unreal.Rotator(-38, 210, 0))

    sky_light = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 4000))
    sky_light.set_actor_label("SkyLight")

    sky_sphere_class = unreal.load_class(None, "/Engine/EngineSky/BP_Sky_Sphere.BP_Sky_Sphere_C")
    if sky_sphere_class:
        sky = unreal.EditorLevelLibrary.spawn_actor_from_class(sky_sphere_class, unreal.Vector(0, 0, 0))
        sky.set_actor_label("SkySphere")
        sky.set_actor_scale3d(unreal.Vector(80, 80, 80))

    fog = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.ExponentialHeightFog, unreal.Vector(0, 0, 0))
    fog.set_actor_label("MorningFog")

    # --- Ground -----------------------------------------------------------------
    spawn_static("Ground", unreal.Vector(0, 0, 0), unreal.Rotator(0, 0, 0), unreal.Vector(70, 70, 1), plane)

    # --- The Great Gate (south) ---------------------------------------------------
    for i, x in enumerate((-700, -400, 400, 700)):
        spawn_static("GateWall_%d" % i, unreal.Vector(x, -2400, 150), unreal.Rotator(0, 0, 0), unreal.Vector(6, 2, 3), cube)
    spawn_static("GateTower_L", unreal.Vector(-560, -2400, 400), unreal.Rotator(0, 0, 0), unreal.Vector(8, 6, 8), cube)
    spawn_static("GateTower_R", unreal.Vector(560, -2400, 400), unreal.Rotator(0, 0, 0), unreal.Vector(8, 6, 8), cube)
    spawn_static("GateArch", unreal.Vector(0, -2400, 560), unreal.Rotator(0, 0, 0), unreal.Vector(12, 2, 1.2), cube)

    # --- The Great Bazaar (center) -------------------------------------------------
    stall_positions = [
        (-900, -1200), (-500, -1000), (-100, -1250), (300, -1050),
        (700, -1200), (-700, -700), (-250, -650), (250, -700), (650, -800),
    ]
    for i, (x, y) in enumerate(stall_positions):
        spawn_static("Stall_%d" % i, unreal.Vector(x, y, 120), unreal.Rotator(0, (i * 37) % 360, 0), unreal.Vector(3, 3, 2.4), cube)

    # --- The Palace (north) ---------------------------------------------------------
    spawn_static("PalaceBlock", unreal.Vector(0, 1600, 300), unreal.Rotator(0, 0, 0), unreal.Vector(30, 14, 6), cube)
    spawn_static("PalaceTower_L", unreal.Vector(-1400, 1400, 500), unreal.Rotator(0, 0, 0), unreal.Vector(6, 6, 10), cube)
    spawn_static("PalaceTower_R", unreal.Vector(1400, 1400, 500), unreal.Rotator(0, 0, 0), unreal.Vector(6, 6, 10), cube)
    spawn_static("ThroneHall", unreal.Vector(0, 2100, 400), unreal.Rotator(0, 0, 0), unreal.Vector(16, 8, 8), cube)

    # Palace courtyard walls
    for x in (-1600, -1100, 1100, 1600):
        spawn_static("CourtyardWall_%d" % x, unreal.Vector(x, 600, 150), unreal.Rotator(0, 0, 0), unreal.Vector(4, 10, 3), cube)
    spawn_static("CourtyardWall_E", unreal.Vector(1700, 900, 150), unreal.Rotator(0, 0, 90), unreal.Vector(4, 10, 3), cube)
    spawn_static("CourtyardWall_W", unreal.Vector(-1700, 900, 150), unreal.Rotator(0, 0, 90), unreal.Vector(4, 10, 3), cube)

    # --- Player start ------------------------------------------------------------------
    player_start = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(0, -2000, 200))
    player_start.set_actor_label("PlayerStart_TenaliArrives")

    # --- Quest triggers -------------------------------------------------------------------
    spawn_trigger("Trigger_PrologueTitle", "GatesReached", unreal.Vector(0, -2000, 200),
                  (600, 600, 400),
                  "VIJAYANAGARA, 1520 CE. The City of Victory. A penniless poet arrives with nothing but his wits.")
    spawn_trigger("Trigger_PalaceCourtyard", "PalaceCourtyard", unreal.Vector(0, 600, 200),
                  (1500, 400, 400),
                  "The Palace Courtyard. Somewhere beyond the throne hall waits the Emperor.")

    # --- NPCs -------------------------------------------------------------------------------
    spawn_npc("NPC_GateGuardBhima", "GateGuard", "Gate Guard Bhima", unreal.Vector(150, -2250, 100), 0)
    spawn_npc("NPC_Meenakshi", "Meenakshi", "Meenakshi the Silk Merchant", unreal.Vector(-100, -1100, 100), 0)
    spawn_npc("NPC_Somas", "FruitSeller", "Somas the Fruit Seller", unreal.Vector(-900, -1100, 100), 300)
    spawn_npc("NPC_Nagaraju", "Barber", "Nagaraju the Barber", unreal.Vector(300, -980, 100), 300)
    spawn_npc("NPC_Kesava", "Potter", "Kesava the Potter", unreal.Vector(-250, -560, 100), 300)
    spawn_npc("NPC_Chamberlain", "Chamberlain", "Chamberlain Timma", unreal.Vector(0, 1350, 100), 0)
    spawn_npc("NPC_King", "King", "Emperor Krishnadevaraya", unreal.Vector(0, 2350, 100), 0)
    spawn_npc("NPC_Priest", "Priest", "Chief Priest Raghavacharya", unreal.Vector(-450, 1500, 100), 0)
    spawn_npc("NPC_Citizen_1", "Citizen", "Citizen of Vijayanagara", unreal.Vector(-1200, -800, 100), 600)
    spawn_npc("NPC_Citizen_2", "Citizen", "Citizen of Vijayanagara", unreal.Vector(1000, -600, 100), 600)
    spawn_npc("NPC_Citizen_3", "Citizen", "Citizen of Vijayanagara", unreal.Vector(200, -400, 100), 600)

    # --- Navmesh for NPC wandering -----------------------------------------------------------
    nav_bounds_class = unreal.load_class(None, "/Script/NavigationSystem.NavMeshBoundsVolume")
    if nav_bounds_class:
        nav = unreal.EditorLevelLibrary.spawn_actor_from_class(nav_bounds_class, unreal.Vector(0, 0, 200))
        nav.set_actor_label("NavMeshBounds")
        nav.set_actor_scale3d(unreal.Vector(50, 60, 6))

    unreal.EditorLevelLibrary.save_current_level()
    unreal.log("Chapter 1 blockout built and saved to %s" % MAP_PATH)


build()
