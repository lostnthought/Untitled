/**
 * @file engine_types.h
 * @brief Engine specific types and defines.
 */

#ifndef ENGINE_TYPES_H
#define ENGINE_TYPES_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <SDL2/SDL.h>
#include <GL/glew.h>
#include "SDL2/SDL_mutex.h"
#include "SDL2/SDL_thread.h"
#include "nk_config.h"
#include "nuklear/nuklear.h"
#include <omp.h>
#include "nuklear/nuklear_sdl_gl3.h"
#include "miniaudio/miniaudio.h"
#include <fftw3.h>
#include "uthash/uthash.h"
#include <stdatomic.h>
#include "utilities/types.h"

/**
 * @defgroup shader_structs_group Shader Structures
 * @brief Avoids polluting main C namespaces. These are for shader-side structures.
 * @{
 */
/** @} */

/**
 * @defgroup audio_group Audio System
 * @brief All of the required structures for the AudioEmitter system.
 * @{
 */
#define MAX_AUDIO_EMITTERS 1024 /**<The maximum amount of AudioEmitter%s*/
#define MAX_AUDIO_EMITTERS_PER_ENTITY 24 /**<How many AudioEmitters an entity can have attached*/
#define LPF_ORDER 2 /**<Used for miniaudio low pass filters*/
/** @} */
/**
 * @defgroup aprobe_group AudioProbe System
 * @brief All of the required structures for the path traced AudioProbe system.
 * @{
 */
/** @} */
/**
 * @defgroup editor_group Editor System
 * @brief All of the required structures for the Editor system.
 * @{
 */
/** @} */

/**
 * @defgroup physics_group Physics System
 * @brief All of the required structures for the Physics system.
 * @{
 */
/** @} */

/**
 * @defgroup ui_group UI System
 * @brief The structures, functions, constants, and variables within the UI and text rendering system.
 * @{
 */
/** @} */

#define PI 3.14159265358979323846

#define FOV 90 /**<FOV constant for player*/
#define VIEW_NEAR 0.1 /**<Near plane for player*/
#define VIEW_FAR 1000.0 /**<Far plane for player*/


#define MAX_INTERP_APROBES 4 /**<Max AudioProbe%s that can be sampled at once*/
#define SAMPLE_RATE 48000 /**<Audio sample rate*/

#define IR_SAMPLE_RATE 48000 /**<Sample rate for baked audio IRs*/
#define EDC_SAMPLE_RATE 48000 /**<EDC sample rate for schroeder integration*/

#define SPEED_OF_SOUND 343.0f /**<Speed of sound constant*/
#define MAX_APROBE_SECONDS 1 /**<Longest amount of AudioProbe samples when baking*/
#define MAX_IR_SAMPLES (IR_SAMPLE_RATE * MAX_APROBE_SECONDS) /**<Maximum IR sample length*/
#define MAX_EDC_SAMPLES (EDC_SAMPLE_RATE * MAX_APROBE_SECONDS) /**<Maximum EDC sample length*/
#define MAX_SAMPLES (SAMPLE_RATE * MAX_APROBE_SECONDS) /**<Max samples for runtime convolution*/
#define AUDIO_PROBE_BINS 48000 /**<The amount of bins (to reduce max sample size)*/
#define AUDIO_KERNEL_SIZE 31 /**<Frequency kernel size for distributing samples during audio bake*/
#define AUDIO_KERNEL_CENTER 15 /**<Center of the kernel for distributing samples during audio bake*/
#define AUDIO_NUM_BANDS 6 /**<The amount of bands to use for audio probe baking*/

#define NUM_PARTITIONS_MAX 96 /**<Amount of max partitions to be used for overlap-add for audio probes + 1 for the tail trick*/
#define NUM_PARTITIONS 95 /**<Amount of max partitions to be used for overlap-add*/
/**
 * @brief Audio frequencies for each band for audio probe baking.
 */
static const float AUDIO_BAND_FREQ[] = {125.0f, 250.0f, 500.0f, 1000.0f, 2000.0f, 4000.0f};  



#define MAX_NUKLEAR_EVENTS 256 /**<Max amount of events to poll in one render step*/
#define MAX_SDL_EVENTS 512 /**<Max amount of events to poll in one render step*/
#define MAX_MESH_NODES 1024 /**<Maximum MeshNode%s in a scene (used for SSBO sizing)*/
#define MAX_MESHES 512 /**<Maximum Mesh%es in a scene (used for SSBO sizing)*/
#define MAX_JOINT_MATRICES 512 /**<Maximum joints in a scene (used for SSBO sizing)*/
#define MAX_INSTANCES 1024 /**<Maximum amount of TransformGPU instances to push in one frame (used for SSBO sizing)*/
#define MAX_MATERIALS 256 /**<Maximum amount of Material%s (used for SSBO sizing)*/
#define MAX_LIGHTS 1024 /**<Maximum amount of Light%s to be pushed per frame (used for SSBO sizing)*/

// TODO remove this define
#define MINIMUM_LIGHT_VISIBILITY_DIST 0.01 /**<Light visibility dist used for culling (only used for spot Light%s(?) now)*/
#define MAX_LIGHTS_PER_MESH 4 /**<Max directional + spot Light%s to push at one time for a Mesh*/

// TODO this might be too small
#define MAX_DRAW_COMMANDS 512 /**<Maxmimum amount of draw commands to push to the gpu*/

#define MAX_DIRECTIONAL_LIGHTS 4 /**<Maxmimum directional Light%s at one time (used for shadowmap sizing)*/

#define MAX_ENTITY_STATES 256 /**<Maximim Entity states for behaviors*/

#define DEFAULT_TEXTURES 5 /**<How many dummy default textures are on init*/

// TODO move this to editor.c
#define MAX_UI_MENU_NAMES 128 /**<Used in editor to determine dropdown size*/

/**
 * @addtogroup editor_group
 * @{
 */
    /**
     * @name Editor Wireframe Sizes
     * @brief Sizes of wireframes for various engine structures.
     * @{
     */
    #define EDITOR_LIGHT_SIZE 0.5f

    #define EDITOR_RPROBE_SIZE 0.5f

    #define EDITOR_AUDIO_EMITTER_SIZE 0.5f 

    #define EDITOR_APROBE_SIZE 0.1f 

    #define EDITOR_APORTAL_SIZE 0.2f 
    /** @} */

/** @} */

#define PERFORMANCE_OVERLAY_TEXT_BOX_COUNT 13 /**<Offset of how many text boxes are used for the debug performance overlay*/

#define BUFFER_FRAMES 3 /**<Triple buffer count*/

#define UBERSHADER_VERSIONS 17 /**<Maxmimum main shader brances*/
#define GBUFFER_VERSIONS 1 /**<Maxmimum gbuffer shader branches*/

#define MAX_PLAYER_CONTACTS 10 /**<Maximum amount of CollisionPoints to consider per frame @ingroup physics_group*/

/**
 * @name Resolutions
 * @brief Sizes of various textures.
 * @{
 */
#define LIGHTMAP_WIDTH 2048  
#define LIGHTMAP_HEIGHT 2048

#define RPROBE_WIDTH 128
#define RPROBE_HEIGHT 128

#define DEFAULT_POINT_LIGHT_SHADOWS_SIZE 128

#define DEFAULT_SHADOW_MAP_SIZE 2048

#define FBM_TEXTURE_SIZE 128
/** @} */



#define MAX_POINT_LIGHT_SHADOWS_CMA 16 /**<Maximum amount of point light shadows in texture depth*/

#define SH_MAX 9 /**<\ingroup aprobe_group Second order spherical harmonics*/

#define MAX_RPROBE_MIPS 1 /**<The amount of mips to allocate for rprobes*/

#define MAX_RPROBES_PER_FRAME 4 /**<Max ReflectionProbe%s to push to UBOs per frame (for sizing)*/

#define SSAO_KERNEL_SIZE 16 /**<SSAO init kernel size*/

#define ACCEL_BETA 0.005f /**<Friction / air accel decay constant*/


/**
 * @name Clustered shading
 * @brief Sizes of cluster grid and constants.
 * @{
 */
#define GRID_X 16  
#define GRID_Y 9
#define GRID_Z 24
#define TOTAL_CLUSTERS (GRID_X * GRID_Y * GRID_Z)
#define MAX_LIGHTS_PER_CLUSTER 12
/** @} */


/**
 * @name ProbeVolume Constants
 * @brief ProbeVolume sizes, amounts, and dimensions. Audio probes have the ability to have different dimensions, while lighting probe volumes are standardized here.
 * @{
 */
#define LPV_SLOTS 6
#define MAX_AUDIO_PROBE_VOLUMES 4
#define PROBE_VOLUME_WIDTH 12
#define PROBE_VOLUME_HEIGHT 12
#define PROBE_VOLUME_DEPTH 12
#define PROBE_VOLUME_DEPTH_PADDED (PROBE_VOLUME_DEPTH + 2) /**<Padding to avoid leaking on edges in Z*/
#define LPV_COUNT (PROBE_VOLUME_WIDTH * PROBE_VOLUME_HEIGHT * PROBE_VOLUME_DEPTH)
#define LPV_PADDED_COUNT (PROBE_VOLUME_WIDTH * PROBE_VOLUME_HEIGHT * PROBE_VOLUME_DEPTH_PADDED)
/** @} */


/**
 * @name EPAWorkspace Maximum Sizes
 * @brief Sizes of statically sized arrays for EPA.
 * @see physics/GJK.c
 * @{
 */
#define MAX_EPA_VERTICES 1024
#define MAX_EPA_FACES 1024
#define MAX_EPA_INDICES 1024
#define MAX_EPA_HORIZON_EDGES 1024
#define MAX_EPA_HORIZON_COUNTS 1024
#define MAX_EPA_VISIBLE_FACES_INDICES 1024
/** @} */


struct AudioProbe; 


/**
 * @brief Enum for debug views that are ubershader branches.
 */
typedef enum DebugView
{

    DVIEW_DEFAULT,
    DVIEW_ALBEDO,
    DVIEW_ARM,
    DVIEW_EMISSIVE,
    DVIEW_AO,
    DVIEW_UV,
    DVIEW_POM_VDIR,
    DVIEW_CLUSTERS,
    DVIEW_NORMAL,
    DVIEW_ORIGINAL_NORMAL,
    DVIEW_DIRECT,
    DVIEW_INDIRECT,
    DVIEW_LM_IRRADIANCE,
    DVIEW_LM_DIRECTIONAL,
    DVIEW_RPROBE,
    DVIEW_SPECULAR,
    DVIEW_MAX

} DebugView;

/**
 * @brief Debug view names used for choosing a debug view.
 */
static const char * const DVIEW_NAMES[] =
{
    "DVIEW_DEFAULT",
    "DVIEW_ALBEDO",
    "DVIEW_ARM",
    "DVIEW_EMISSIVE",
    "DVIEW_AO",
    "DVIEW_UV",
    "DVIEW_POM_VDIR",
    "DVIEW_CLUSTERS",
    "DVIEW_NORMAL",
    "DVIEW_ORIGINAL_NORMAL",
    "DVIEW_DIRECT",
    "DVIEW_INDIRECT",
    "DVIEW_LM_IRRADIANCE",
    "DVIEW_LM_DIRECTIONAL",
    "DVIEW_RPROBE",
    "DVIEW_SPECULAR"
};

/**
 * @brief Postprocess options.
 */
typedef enum PostprocessToggles
{
    PP_MBLUR, PP_DOF, PP_BLOOM, PP_NOISE, PP_ACES, PP_LUT, PP_MAX
} PostprocessToggles;

/**
 * @brief Postprocess debug view shader branches.
 */
typedef enum PostprocessDView
{
    PPDVIEW_DEFAULT,
    PPDVIEW_DEPTH,
    PPDVIEW_VEL,
    PPDVIEW_BOKEH,
    PPDVIEW_LM,
    PPDVIEW_MAX
} PostprocessDView;

/**
 * @brief Postprocess debug view names used for choosing.
 */
static const char * const PPDVIEW_NAMES[] =
{
    "PP_DVIEW_DEFAULT",
    "PPDVIEW_DEPTH",
    "PPDVIEW_VEL",
    "PPDVIEW_BOKEH",
    "PPDVIEW_LM",
    "PPDVIEW_MAX",
};

/**
 * @brief Fullscreen options.
 * @see render_main_menu().
 */
typedef enum FullscreenOptions
{

    FSOPT_FULLSCREEN,
    FSOPT_BORDERLESS,
    FSOPT_WINDOWED,
    FSOPT_MAX

} FullscreenOptions;

/**
 * @brief Fullscreen option names.
 * @see render_main_menu().
 */
static const char * const FULLSCREEN_OPTION_NAMES[] =
{
    "FULLSCREEN",
    "BORDERLESS",
    "WINDOWED"
};

/**
 * @brief MSAA options handled in render_main_menu(). 
 */
typedef enum MSAASampleOptions
{

    MSAA_2, MSAA_4, MSAA_8, MSAA_16, MSAA_SAMPLE_OPTIONS_MAX

} MSAASampleOptions;


typedef struct PhysicsComponent PhysicsComponent;

/**
 * @brief Type for one FFT partiton for overlap-add.
 * @ingroup aprobe_group
 */
typedef fftwf_complex * PartitionTableChannel[NUM_PARTITIONS];

/**
 * @brief Type for two channels (stereo) for overlap-add.
 * @ingroup aprobe_group
 */
typedef PartitionTableChannel PartitionTable[2];


#define PARTITION_BUFFERS 4 /**<The amount of audio partition back buffers.*/


/**
 * @brief Gbuffer textures. Gbuffer is unused currently as it is has been repurposed as a depth-only pass but is toggleable.
 */
typedef enum GBufferTextureNames
{
     GVEL, GUV, GNORMAL, GPOMDEPTH, GALBEDO, GEXTRA
} GBufferTextureNames;


/**
 * @brief The depth modes for initializing depth textures.
 * @see generate_gl_texture()
 */
typedef enum DepthMode
{
     DEPTH_MODE_NONE, DEPTH_MODE_NO_HW, DEPTH_MODE_HW
} DepthMode;



/**
 * @brief The selection mode for the editor. Depending on which one is enabled, you can select specific structures via clicking in edit mode.
 * @see core/input.c
 */
typedef enum SelectionMode
{

    SELMODE_MN, /**<MeshNode*/
    SELMODE_LIGHT, /**<Light*/
    SELMODE_LPV, /**<Lighting ProbeVolume (LPV)*/
    SELMODE_RPROBE, /**<ReflectionProbe*/
    SELMODE_ENTITY, /**<Entity*/
    SELMODE_TEXTBOX, /**<TextBox*/
    SELMODE_UIELEMENT, /**<UIElement*/
    SELMODE_APV, /**<Audio ProbeVolume (APV)*/
    SELMODE_APORTAL, /**<AudioPortal*/
    SELMODE_AEM, /**<AudioEmitter*/
    SELMODE_ASSETINSTANCE, /**<AssetInstance*/
    
} SelectionMode;


/**
 * @brief The Editor menu names rendered in editor/editor.c.
 * @see render_main_menu()
 */
typedef enum MenuNames
{
    MENU_MAIN, MENU_MN, MENU_MATERIAL, MENU_LIGHT, MENU_ENT, MENU_TEXT, MENU_UI, MENU_AUDIO, MENU_LPROBE, MENU_AINST, MENU_MAX
} MenuNames;




typedef struct Filter Filter;
/**
 * @brief Filters to be used for filtering out entities for triggers.
 */
struct Filter
{
    
    void * val;
    size_t byte_size;
    bool (*fn)(void*, Filter*);
    
} ;

/**
 * @brief Types of Trigger%s.
 */
typedef enum TriggerType
{

    TRIGGER_NONE,
    TRIGGER_ONESHOT,
    TRIGGER_CONTINUOUS

} TriggerType;

/**
 * @brief Trigger%s that cause events or persisting effects.
 */
typedef struct Trigger
{

    TriggerType type;
    OBB obb;
    void (*fn)(void*);
    
} Trigger;

/**
 * @brief Performance query types used to profile the render loop.
 * @see main()
 */
typedef enum PerformanceQueryTypes
{

    PQUERY_CULL,
    PQUERY_PL,
    PQUERY_SM,
    PQUERY_GBUFFER,
    PQUERY_DOF,
    PQUERY_SSAO,
    PQUERY_TAA,
    PQUERY_SSR,
    PQUERY_BLOOM,
    PQUERY_RENDER,
    PQUERY_MAIN,
    PQUERY_MAX

} PerformanceQueryTypes;



#define MAX_RPROBES 256 /**<The maximum amount of RProbe%s to send to the GPU at once.*/

/**
 * @brief Enum for types of Light%s.
 */
typedef enum LightType : uint32_t
{
    
    POINT_LIGHT,
    DIRECTIONAL_LIGHT,
    SPOT_LIGHT,
    AREA_LIGHT,
    MAX_LIGHT_TYPES

} LightType;




#define MAX_TEX_LABELS 600 /**<The maximum amount of labels for a ComboLabel.*/
#define LABEL_LEN 256 /**<The maximum label length of labels in a ComboLabel.*/

/**
 * @brief Alpha mode to determine Material blending. 
 */
typedef enum AlphaMode
{
    ALPHA_OPAQUE, ALPHA_MASK, ALPHA_BLEND
} AlphaMode;









typedef struct Entity Entity;

/**
 * @brief Defines collision types with different behaviors and mesh setup and validation. 
 * @see PhysicsComponent
 * @see physics/physics.c
 * @see core/camera.c
 * @ingroup physics_group
 */
typedef enum CollisionType
{

    COL_TRIANGLE, /**<The triangle BVH is generated for this mesh and triangle tests are performed on it.*/
    COL_HULL, /**<Incremental hull generates a ConvexHull which is used for collision tests.*/
    COL_CAPSULE /**<A capsule is constructed via AABB dimensions and is used for collision tests.*/

} CollisionType;

/**
 * @brief Defines physics types with different behaviors in impulse resolution. 
 * @see PhysicsComponent
 * @see physics/physics.c
 * @see core/camera.c
 * @ingroup physics_group
 */
typedef enum PhysicsType
{

    PHYSICS_NONE, /**<Unused.*/
    PHYSICS_FULL, /**<All impulse resolution options applied.*/
    PHYSICS_NO_ROT, /**<Angular velocity is disabled.*/
    PHYSICS_GRAVITY_ONLY /**<Only gravity is applied and cannot be moved via external forces.*/

} PhysicsType;





/**
 * @brief Animation targets based on type to cast. 
 * @see AnimationTrack
 * @see AnimationComponent
 * @see core/animation.c
 */
typedef enum AnimationTargetType
{
    ANIM_TARGET_FLOAT, ANIM_TARGET_VEC3, ANIM_TARGET_INT, ANIM_TARGET_BOOL, ANIM_TARGET_MAX
} AnimationTargetType;

/**
 * @brief Indicates what type of structure the animation is targeting. 
 * @see AnimationTrack
 * @see AnimationComponent
 * @see core/animation.c
 */
typedef enum AnimationDataType
{
    ANIM_DATA_MN, ANIM_DATA_MESH, ANIM_DATA_AC, ANIM_DATA_PC, ANIM_DATA_ENT, ANIM_DATA_LIGHT, ANIM_DATA_ASSET_INSTANCE, ANIM_DATA_ASSET, ANIM_DATA_RPROBE, ANIM_DATA_MAX
} AnimationDataType;



#define MAX_KEYFRAMES 64 /**<Maximum AnimationKeyframe%s in an AnimationTrack.*/


#define MAX_TRACKS 64  /**<Maximum AnimationTrack%s in an AnimationComponent.*/


/**
 * @brief Types of Entity used for Filter%s. 
 * @see Entity
 * @see Filter
 */
typedef enum EntityType
{

    ENTITY_NONE,
    ENTITY_TRIGGER,
    ENTITY_FILTER
    
} EntityType;

/**
 * @brief Entity State%s that change behaviors and available reactions to Trigger%s. 
 * @see Entity
 * @see Filter
 * @see State
 */
typedef enum StateType
{

    ESTATE_NONE,
    ESTATE_PLAYER_INTERACT,
    ESTATE_COMBAT,
    ESTATE_TRIGGER,
    ESTATE_IDLE,
    ESTATE_DAMAGED,
    ESTATE_KILLED,
    ESTATE_DISABLED,
    ESTATE_MAX
    
} StateType;


/**
 * @brief Entity State%s that control what functions are available for an Entity.
 * @see Entity
 * @see Filter
 */
typedef struct State
{

    char name[256];
    void (*fn[ESTATE_MAX])(void*);
    
} State;



// TODO Probably expand this or change this number.
#define MAX_NODE_CHILDREN 128 /**<Maximum amount of direct MeshNode children to be stored in a MeshNode.*/


/**
 * @brief Where Material textures are saved upon loading from file.
 * @see Material
 * @see Globals
 */
typedef struct Image
{

    char path[256];      /**<The path to the Image.*/
    char mime_type[256]; /**<Unused, refer to GLTF spec.*/
    char name[256];      /**<The name of the Image file.*/
    int channels;        /**<The amount of channels for an Image (RGBA).*/
    unsigned char * buf; /**<If available, the raw bytes of the Image.*/
    GLuint i;            /**<The handle for the texture.*/
    GLuint64 handle;     /**<The handle for the bindless texture.*/
    int width;           
    int height;          
    bool sRGB;           /**<To load in this Image as sRGB.*/

    GLint min_filter;    /**<Refer to OpenGL texture loading.*/
    GLint mag_filter;    /**<Refer to OpenGL texture loading.*/
    GLint wrap_s;        /**<Refer to OpenGL texture loading.*/
    GLint wrap_t;        /**<Refer to OpenGL texture loading.*/
    
} Image;


/**
 * @brief Types of Animation interpolation.
 * @see Animation
 * @see GLTFDoc
 */
typedef enum {LINEAR, STEP, CUBICSPLINE } AnimationInterpolation;

/**
 * @brief What an GLTFAnimationChannel is targeting.
 * @see Animation
 * @see GLTFDoc
 */
typedef enum { TARGET_TRANSLATION, TARGET_ROTATION, TARGET_SCALE, TARGET_WEIGHTS }AnimationPath;



/**
 * @brief The maximum amount of animation indices per GLTFSkin.
 * @todo Remove this maximum or increase it.
 */
#define MAX_ANIMATION_INDICES 256 

/**
 * @brief A instance of an Asset that retains its node structure but can be duplicated into multiple instances that are independent.
 * @see Asset
 * @see ::ASSET_INSTANCES
 * @see init_new_asset_instance()
 * @warning @todo Very important: The first_skin is not actually in use and needs to be resolved to use skin_indices instead in init_new_asset_instance()
 */
typedef struct AssetInstance
{

    size_t id;             /**<The ID in ::ASSET_INSTANCES.*/
    size_t first_skin;     /**<Refer to todo*/
    size_t skin_count;     /**<The amount of GLTFSkin%s in this instance.*/

    int asset_id;          /**<The Asset ID in Globals.assets.*/
    size_t node_count;     /**<The amount of MeshNode%s in this instance.*/
    size_t * node_indices; /**<The indices of MeshNode%s spawned from this instance inside of Globals.mesh_nodes.*/
    size_t * skin_indices; /**<The indices of GLTFSkin%s spawned from this instance inside of Globals.skins.*/

    /**
     * @name Model Matrix
     * @brief This transform is applied before all transforms in update_scene_nodes(). It is the transform for the entire instance.
     * @{
     */
    vec3 tr;               
    vec4 rot;              
    vec3 scale;            
    mat4 model;            
    /** @} */

    bool free;             /**<Indicates an empty slot in ::ASSET_INSTANCES.*/
    AABB aabb;             /**<The AABB over each MeshNode via Asset.*/
    
} AssetInstance;


typedef struct MeshNode MeshNode;
typedef struct GLTFSkin GLTFSkin;
typedef struct Animation Animation;
/**
 * @brief An Asset after it is loaded in from file into Globals.assets. It is a template for AssetInstance%s.
 * @see AssetInstance
 * @see Globals.assets
 */
typedef struct Asset
{

    char path[256];         /**<The path to the Asset.*/
    Vector mesh_indices;    /**<int - Indices into Globals.meshes which indicate what Mesh%es are within this Asset.*/
    struct MeshNode * nodes;       
    size_t node_count;      
    struct GLTFSkin * skins;       
    size_t skin_count;      
    Animation * animations; 
    size_t animation_count; 

    int asset_id;           /**<The ID into Globals.assets.*/
    AABB aabb;              /**<AABB over each MeshNode for this Asset.*/
    
} Asset;




/**
 * @brief A node inside of the min_heap of an AStarWorkspace. 
 * @see a_star_aportal()
 * @see AStarWorkspace
 */
typedef struct OpenNode
{

    int i;      /**<The index into the array of whatever is being traversed.*/
    float g;    /**<The g score: current score of the path.*/
    float f;    /**<The f score: score from neighbor to end.*/
    int parent; /**<The index of the parent of this neighbor.*/

} OpenNode;


#define MAX_PORTALS 256 /**<The maximum amount of portals that are allocated to AStarWorkspace.path*/

/**
 * @brief A running stack of nodes in a path that tracks where they came from so they can be retraced at the end. 
 * @see a_star_aportal()
 */
typedef struct AStarStateStack
{

    float g; /**<The g score: current score of the path.*/
    float f; /**<The f score: score from neighbor to end.*/
    int came_from; /**<The index into the array of traversed items that this node came from.*/
    int run_id; /**<Makes sure that no old stack items are used. A new run is started on each a_star call.*/

} AStarStateStack;

/**
 * @brief The workspace for conducting a-star pathfinding/. 
 * @see a_star_aportal()
 * @todo Expand path size or make it reallocatable because the current limit is minimal.
 */
typedef struct AStarWorkspace
{

    AStarStateStack * stack; /**<The stack that tracks where each node connects so that it can be backtracked.*/
    int * path;              /**<The path indices that are returned.*/
    int path_count;          /**<The final path count.*/

    Vector min_heap;         /**<OpenNode - the heap of nodes that are pushed and popped until there are none left or it reaches the end.*/
    int current_run;         /**<The current run indicates what AStarStateStack entries we can use.*/
    
} AStarWorkspace;



static const ivec3 DEFAULT_APV_RES = {6, 6, 6}; /**<When APV%s are spawned, they use this.*/
static const ivec3 DEFAULT_LPV_RES = {PROBE_VOLUME_WIDTH, PROBE_VOLUME_HEIGHT, PROBE_VOLUME_DEPTH}; /**<What LPV%s should always be at to match texture dimensions.*/


/**
 * @brief The ProbeVolume%s for APV%s and LPV%s, controlled by OBB%s. 
 * @see load_audio_pv()
 * @see APV
 * @see LPV
 * @ingroup aprobe_group
 */
typedef struct ProbeVolume
{

    size_t byte_offset; /**<The byte offset into the binary file storing this volume.*/
    size_t size;        /**<The byte size of this volume.*/
    OBB obb;            /**<The OBB that defines the size.*/
    ivec3 resolution;   /**<The resolution in X, Y, Z.*/
    
} ProbeVolume;

/**
 * @brief A ProbeVolume for AudioProbe%s. 
 * @see load_audio_pv()
 * @see AudioProbe
 * @ingroup aprobe_group
 */
typedef struct APV
{
    
    int pv_id;                 /**<Which ProbeVolume in SceneData.audio_probe_volumes.*/
    struct AudioProbe * audio_probes; /**<The probes in the volume, loaded in from binary.*/

} APV;


/**
 * @brief A ProbeVolume for indirect lighting probes. 
 * @see load_lighting_pv()
 * @see bake_lighting_probe_volume()
 */
typedef struct LPV
{
    
    int pv_id;       /**<The ProbeVolume in SceneData.lighting_probe_volume.*/

    /**
     * @brief The raw SH data. 
     * @details P = ::LPV_PADDED_COUNT, 3 = [R, G, B], SH = ::SH_MAX
     * \f$(P * 3 * SH)\f$.
     */
    float * lprobes;

} LPV;



/**
 * @brief Registry for folders that are used for dropdowns in the editor UI. 
 * @see render_editor_menu()
 * @see init_file_directory_registries()
 * @see render_file_directory_dropdown()
 */
typedef struct FileDirectoryRegistry
{

    Vector names;          /**<The name of each file in the directory.*/
    char suffix[256];      /**<The suffix to append to the end of the file when searching.*/
    bool search_suffix;    /**<If there is a suffix.*/
    char directory[256];   /**<Path to directory for the file.*/
    int current_selection; /**<The file that is currently selected (starts at 0).*/
    nk_bool open;          /**<If the directory is currently open in a dropdown.*/
    
} FileDirectoryRegistry;

/**
 * @brief OpenGL shader Uniforms. 
 * @see core/shaders.c
 */
typedef struct Uniform
{
    GLuint location;
    char name[256];
} Uniform;

/**
 * @brief OpenGL ShaderProgram%s: vertex, fragment, geometry, and compute. 
 * @see core/shaders.c
 * @todo Expand uniform count or make it dynamic?
 */
typedef struct ShaderProgram
{

    GLuint program;       /**<Program handle.*/
    uint32_t perm;        /**<Which permutation of a shader branch this is.*/
    char name[256];       /**<Name of the shader.*/
    char vert_path[256];  /**<Path to vertex shader (or compute shader).*/
    char geom_path[256];  /**<Path to geometry shader.*/
    char frag_path[256];  /**<Path to fragment shader.*/

    Uniform uniforms[32]; /**<Uniform%s for shader data.*/
    
} ShaderProgram;

/**
 * @brief An unused abstraction for VertexLayout%s. 
 * @note In an older engine, there was the capability to design your own layouts and render passes. This functionality is not necessary in this engine, and so there is only one VertexLayout currently.
 */
typedef struct VertexLayout {
    
    char name[256];
    size_t attrib_count;
    GLsizei vertex_size;   
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    GLenum buffer_usage; // GL_STATIC_DRAW
    int buffer_override; // for static buffers
    GLenum buffer_target; // GL_ARRAY_BUFFER
    void * buffer_override_data;
    size_t current_offset;
    size_t current_capacity;
    size_t current_index_offset;
    size_t current_index_capacity;
    Vector meshes;
    
} VertexLayout;

    

#endif 
