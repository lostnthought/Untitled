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
 * @brief Avoids polluting main C namespaces.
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
 * @brief Texture abstraction for init. Each field corresponds to an OpenGL equivalent.
 * @see generate_gl_texture()
 * @see init_gl_texture()
 */
typedef struct GLTexture
{

    GLint min_filter;
    GLint mag_filter;
    GLint wrap_s;
    GLint wrap_t;
    GLint wrap_r;
    GLint internal_format;
    GLenum format;
    GLenum type;
    GLenum target;
    GLsizei w, h, d;
    GLsizei levels;
    vec4 border_color;
    GLuint i; /**<The image handle for this texture.*/
    DepthMode dm; /**<If this is a depth texture and what mode it is.*/
    bool multisampled; /**<If this is a multisampled texture.*/
    int samples; /**<If multisampled, how many samples.*/
    bool fixed_sample_locations; /**<This is set to true if multisampled and is standard for MSAA.*/
    
} GLTexture;

/**
 * @brief The abstraction for a renderbuffer in OpenGL. Mainly used for multisampled contexts.
 * @see init_fbo()
 */
typedef struct GLRenderbuffer
{
    
    GLuint i;
    GLint internal_format;
    GLsizei w, h, d;
    bool multisampled;
    int samples;

} GLRenderbuffer;


/**
 * @brief The abstraction for a framebuffer in OpenGL.
 * @see init_fbo()
 */
typedef struct Framebuffer
{

    int texture_count; /**<The amount of GLTexture%s bound.*/
    int rbo_count; /**<The amount of GLRenderbuffer%s bound.*/
    GLuint fbo; /**<The handle for this fbo.*/
    GLTexture texture[6]; /**<The textures bound to this fbo.*/
    GLRenderbuffer renderbuffers[6]; /**<The renderbuffers bound to this fbo.*/
    GLTexture depth_texture; /**<The normal depth texture, if there is one.*/
    GLRenderbuffer depth_rbo; /**<The renderbuffer depth texture, if there is one.*/
    int w, h; /**<Dimensions.*/
    
} Framebuffer;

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



/**
 * @brief DrawArraysIndirect commands are used for static meshes (eg. those that can be lightmapped).
 * @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDrawArraysIndirect.xhtml
 */
typedef struct DrawArraysIndirectCommand {

    uint32_t count;
    uint32_t instanceCount;
    uint32_t first;
    uint32_t baseInstance;
    uint32_t instanceOffset; /**<This tracks how many offsets were pushed in a frame and is used in the prefix sum.*/
    uint32_t pad0;

} DrawArraysIndirectCommand;

/**
 * @brief DrawArraysIndirect commands are used for non-static meshes.
 * @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDrawElementsIndirect.xhtml
 */
typedef struct DrawElementsIndirectCommand {

    uint32_t count;
    uint32_t instanceCount;
    uint32_t firstIndex;
    uint32_t baseVertex;
    uint32_t baseInstance;
    uint32_t instanceOffset; /**<This tracks how many offsets were pushed in a frame and is used in the prefix sum.*/ 

} DrawElementsIndirectCommand;

/**
 * @brief The global visibility buffer that holds all indices to instances per frame after they are pushed during culling.
 * @see ::GLOBAL_INSTANCE_SSBO
 * @see render/cull_draw_calls.comp
 */
typedef struct GlobalInstanceGPU
{
    uint32_t visibility[MAX_MESHES * MAX_INSTANCES];
} GlobalInstanceGPU;


/**
 * @brief MeshNode structure padded for GPU (::MESH_NODE_SSBO)
 * @see ::MESH_NODE_SSBO
 * @see render/dynamic.vert
 */
typedef struct MeshNodeDataGPU
{

    /**
     * @name AABB
     * @brief The transformed aabb of the mesh node.
     * @{
     */
    vec4 min;
    vec4 max;
    vec4 center;
    vec4 extents;
    /** @} */

    uint32_t instance_count; /**<Used to be used to find the instance being rendered, but now that's on the transform data itself.*/
    uint32_t static_mesh;
    uint32_t lm_offset; /**<The lightmap offset into ::LIGHTMAP_SSBO where this mesh node starts.*/
    uint32_t material;
    uint32_t first;
    uint32_t count;
    uint32_t pad0;
    uint32_t pad1;

} MeshNodeDataGPU;

/**
 * @brief MeshNode buffer structure for ::MESH_NODE_SSBO
 * @see ::MESH_NODE_SSBO
 */
typedef struct MeshNodeSSBO
{
    float focal_distance; /**<The current focal distance found via compute shader, transported via this ssbo to coc.*/
    uint32_t pad0;
    uint32_t pad1;
    uint32_t pad2;
    MeshNodeDataGPU mns[MAX_MESH_NODES];
} MeshNodeSSBO;

/**
 * @brief TransformGPU buffer structure for ::INSTANCE_SSBO. Triple buffered and submitted into each frame for each mesh node.
 * @see ::INSTANCE_SSBO
 */
typedef struct TransformGPU
{

    uint32_t mn_id; /**<The MeshNode this belongs to.*/
    uint32_t command_id; /**<The DrawCommand this refers to.*/
    uvec2 directional_lights; /**<Directional Light%s count and offset.*/
    uvec2 spot_lights; /**<Spot Light%s count and offset.*/
    uint32_t skin_offset; /**<The GLTFSkin matrix offset for this transform.*/
    uint32_t material; /**<The Material ID for this submesh.*/
    mat4 tr; /**<The Transform's matrix.*/
    
} TransformGPU;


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


/**
 * @brief Main rendering vertex.
 * @see ::MAIN_VBO
 * @see render/dynamic.vert
 */
typedef struct MainVertex
{

    vec3 pos; /**<The position.*/
    vec3 normal; /**<The normal.*/
    vec4 tangent; /**<The tangent for TBN construction. This is supplied by GLTF.*/
    ivec4 joint_indices; /**<The indices for each joint matrix (skeletal animations).*/
    vec4 weights; /**<The weights each joint is multiplied by.*/
    vec2 uv; /**<The texture coordinates.*/

} MainVertex;

/**
 * @brief The structure used when rasterizing lightmap data to a texture before baking.
 * @see bake_lightmap()
 */
typedef struct LightmapVertex
{
   
    vec3 pos; /**<The position.*/
    vec3 normal; /**<The normal.*/
    vec2 uv; /**<The texture coordinates for the actual face's GLTexture.*/
    vec2 lm_uv; /**<The texture coordinates for the LightmapAtlas.*/
    int material_id; /**<The Material this belongs to.*/
    int tri_id; /**<The ID of the MeshFace.*/
    
} LightmapVertex;


/**
 * @brief The structure used for debug wireframes.
 * @see ::WIREFRAME_VBO
 */
typedef struct DebugVertex
{
    vec3 pos;
    vec3 color;
    
} DebugVertex;

/**
 * @brief The structure used for rendering TextBox%es.
 * @see bake_lightmap()
 */
typedef struct TextVertex
{

    vec2 pos; /**<The position.*/
    vec2 uv; /**<The Font atlas coordinates.*/
    vec2 center; /**<The center of the TextBox before transform (should be 0,0 if justified center).*/
    vec4 color; /**<The color of the text.*/
    vec4 fill; /**<The fill color for the TextBox.*/
    uint32_t state; /**<The current UIState.*/
    uint32_t uID; /**<The ID in the ::TEXT_BOX_SSBO.*/

} TextVertex;

/**
 * @brief The structure used for uploading matrices for directional Light%s used when rendering shadowmaps.
 * @see ::LIGHT_CAM_UBO
 */
typedef struct ShadowmapUBO
{
    mat4 proj[MAX_DIRECTIONAL_LIGHTS];
    mat4 view[MAX_DIRECTIONAL_LIGHTS];
    
} ShadowmapUBO;


/**
 * @brief The structure uploaded to the GPU for providing the current resolution (fairly unused).
 * @see ::RENDER_UBO
 */
typedef struct RenderData
{
    ivec4 resolution;

} RenderData;


/**
 * @brief The structure for ReflectionProbe%s padded for the GPU. Stores AABB bounds
 * @see ::RPROBE_SSBO
 */
typedef struct RProbe
{
    vec3 center;
    uint32_t pad0;
    vec3 min;
    uint32_t pad1;
    vec3 max;
    uint32_t pad2;
    
} RProbe;

#define MAX_RPROBES 256 /**<The maximum amount of RProbe%s to send to the GPU at once.*/
/**
 * @brief The structure for RProbe%s sent to the GPU.
 * @see ::RPROBE_SSBO
 */
typedef struct RProbeData
{

    RProbe probes[MAX_RPROBES];
    
} RProbeData;

/**
 * @brief Simply stores the positions for audio probes during the bake.
 * @see bake_audio_probe_volume()
 * @ingroup aprobe_group
 */
typedef struct AudioProbeGPU
{
    vec3 pos;
    uint32_t pad0;
} AudioProbeGPU;

/**
 * @brief Each ray's samples when baking AudioProbe%s, padded for GPU.
 * @see audio/audio_probe_bake.comp
 * @ingroup aprobe_group
 */
typedef struct AudioSampleGPU
{

    vec3 arrival_dir; /**<The direction the ray was traveling to this position.*/  
    float time_of_flight; /**<The time that it takes for the sample to reach this position in total dist + dist to probe.*/  
    vec3 pos; /**<The hit position.*/  
    uint32_t valid; /**<If it is occluded then it is not valid. Also, empty samples after the ray dies out are not valid.*/  
    float energy[6]; /**<The energy per band.*/  
    uint32_t pad0;
    uint32_t pad1;
    float abs_energy[6]; /**<The energy per band with only absorption and no scattering.*/  
    uint32_t pad4;
    uint32_t pad5;

} AudioSampleGPU;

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



/**
 * @brief The GPU side structure for Light%s padded for GPU. 
 * @see Globals.lights
 * @see ::LIGHT_SSBO
 * @see upload_lights()
 * @see copy_light_to_gpu_light()
 */
typedef struct LightGPU
{
    
    vec3 pos;
    uint32_t entity_id;
    
    vec3 dir;
    float outer_cos; /**<Precomputed when uploading to the GPU for #SPOT_LIGHT%s.*/ 

    vec3 rgb;
    float cos_diff; /**<Precomputed when uploading to the GPU for #SPOT_LIGHT%s.*/

    float intensity;
    LightType light_type;
    float inner_angle;
    float outer_angle;

    float radius;
    uint32_t layer;
    uint32_t mesh;
    uint32_t tri;

    float area;
    uint32_t bvh_index;
    uint32_t pad1;
    uint32_t pad2;
    
} LightGPU;

#define MAX_TEX_LABELS 600 /**<The maximum amount of labels for a ComboLabel.*/
#define LABEL_LEN 256 /**<The maximum label length of labels in a ComboLabel.*/

/**
 * @brief Alpha mode to determine Material blending. 
 */
typedef enum AlphaMode
{
    ALPHA_OPAQUE, ALPHA_MASK, ALPHA_BLEND
} AlphaMode;



/**
 * @brief The GPU side padded structure for Material%s. 
 * @see Material
 * @see ::MATERIAL_SSBO
 */
typedef struct MaterialGPU
{

    vec4 ambient;

    vec4 diffuse;

    vec4 specular;

    vec4 emissive;

    float absorption_coefficients[AUDIO_NUM_BANDS];
    uint32_t pad0;
    uint32_t pad1;

    float scattering_coefficients[AUDIO_NUM_BANDS];
    uint32_t pad2;
    uint32_t pad3;

    uint64_t albedo_handle;
    uint64_t normal_handle;
    uint64_t arm_handle;
    uint64_t emissive_handle;

    float metallic;
    float roughness;
    float ao_strength;
    float normal_scale;
    uint32_t alpha_mode;
    float alpha_cutoff;
    uint32_t double_sided;
    float emissive_strength;


} MaterialGPU;

/**
 * @brief The GPU side SSBO structure. 
 * @see Material
 * @see MaterialGPU
 * @see ::MATERIAL_SSBO
 */
typedef struct MaterialData
{
    
    MaterialGPU materials[MAX_MATERIALS];
    
} MaterialData;

/**
 * @brief The GPU side structure of a Point, used for path traced baking. 
 * @see Point
 * @see ::VERTEX_SSBO
 */
typedef struct VertexGPU
{

    vec3 pos;
    uint32_t pad0;
    vec3 normal;
    uint32_t pad1;
    vec2 uv;
    uint32_t pad2;
    uint32_t pad3;
    
} VertexGPU;

/**
 * @brief The GPU side structure for the SSBO of Point%s. 
 * @see Point
 * @see ::VERTEX_SSBO
 */
typedef struct VertexData
{
    
    VertexGPU * vertices;
    
} VertexData;

/**
 * @brief The GPU side structure of a MeshFace, used for path traced baking. 
 * @see MeshFace
 * @see ::TRI_SSBO
 */
typedef struct TriGPU
{

    uvec3 indices; /**<Unused - the indices of each point.*/
    uint32_t material_id;
    vec3 normal;
    uint32_t mesh_id; /**<The Mesh id.*/
    uint32_t bvh_index; /**<Global: The bvh index + the offset for the current Mesh.*/
    uint32_t tri_idx; /**<Local: The bvh index for this MeshFace.*/
    uint32_t pad1;
    uint32_t pad2;
    
    /**
     * @name Vertices
     * @brief The vertices for this MeshFace.
     * @{
     */
    VertexGPU v0;
    VertexGPU v1;
    VertexGPU v2;
    /** @} */
    
} TriGPU;

/**
 * @brief The GPU side structure for the SSBO of MeshFace%s. 
 * @see MeshFace
 * @see ::TRI_SSBO
 */
typedef struct TriData
{
    
    TriGPU * tris;
    
} TriData;

/**
 * @brief The GPU side structure of a Mesh, used for path traced baking. 
 * @see Mesh
 * @see ::MESH_SSBO
 */
typedef struct MeshGPU
{

    uint32_t mesh_node_id;
    uint32_t mesh_id;

    uint32_t node_offset; /**<Where the BVHNode%s start in the SSBO.*/
    uint32_t node_count; /**<How many BVHNode%s are in this Mesh.*/
    uint32_t vertex_offset; /**<Where the VertexGPU%s for this Mesh start in the SSBO.*/
    uint32_t vertex_count; /**<How many VertexGPU%s this Mesh has.*/
    uint32_t tri_offset; /**<Where the TriGPU%s for this Mesh start in the SSBO.*/
    uint32_t tri_count; /**<How many TriGPU%s there are for this Mesh.*/
    uint32_t bvh_index; /**<The BVH index for this Mesh in the scene BVH.*/
    uint32_t is_static; /**<If the mesh is not static it is not considered for path tracing.*/
    uint32_t skip_directional_light; /**<Skip directional lights so that they go through this Mesh.*/
    uint32_t pad2;

    mat4 global_matrix;
    mat4 inverse_global_matrix;
    
} MeshGPU;

/**
 * @brief The GPU side structure for the SSBO of Mesh%s. 
 * @see Mesh
 * @see ::MESH_SSBO
 */
typedef struct MeshData
{
    
    MeshGPU * meshes;
    
} MeshData;

/**
 * @brief The GPU side structure of an AABB, used for path traced baking. 
 */
typedef struct AABBGPU
{

    vec3 min;
    uint32_t pad0;
    vec3 max;
    uint32_t pad1;
    vec3 center;
    uint32_t pad2;
    vec3 extents;
    uint32_t pad3;
    
} AABBGPU;

/**
 * @brief The GPU side structure of a BVHNode, used for path traced baking. 
 * @see ::MESH_BVH_SSBO
 * @see ::SCENE_BVH_SSBO
 */
typedef struct BVHNodeGPU
{

    int32_t left;
    int32_t right;
    int32_t parent;
    int32_t index;

    int32_t first_index;
    int32_t count;
    int32_t next;
    float flux;

    vec3 min;
    float emissive_flux;
    vec3 max;
    uint32_t pad2;
    vec3 center;
    uint32_t pad3;
    vec3 extents;
    uint32_t pad4;
    
} BVHNodeGPU;

/**
 * @brief The GPU side structure for the SSBO of BVHNode%s. 
 * @see ::MESH_BVH_SSBO
 * @see ::SCENE_BVH_SSBO
 */
typedef struct BVHGPU
{

    BVHNodeGPU * nodes;
    
} BVHGPU;

/**
 * @brief Used to store SH coefficients when baking LPV%s into ProbeVolume%s. 
 * @see bake_lighting_probe_volume()
 */
typedef struct SHDataGPU
{
    vec3 pos;
    uint32_t pad0;
    vec4 coefficients[SH_MAX];
} SHDataGPU;

/**
 * @brief GPU side structure for an OBB. Used for LPV sampling. 
 * @see render/dynamic.vert
 */
typedef struct OBBGPU
{

    vec3 center;
    uint32_t loaded;
    vec3 axis_x;
    uint32_t pad1;
    vec3 axis_y;
    uint32_t pad2;
    vec3 axis_z;
    uint32_t pad3;
    vec3 extents;
    uint32_t pad4;

} OBBGPU;

/**
 * @brief GPU side structure for an OBB UBO. Used for LPV sampling. 
 * @see ::PROBE_VOLUME_UBO
 * @see render/dynamic.vert
 */
typedef struct ProbeVolumeUBO
{
    
    OBBGPU obb[LPV_SLOTS];
    
} ProbeVolumeUBO;

/**
 * @brief The UBO structure for pushing the closest ReflectionProbe%s to the main shader. 
 * @see ::RPROBE_UBO
 * @see render/dynamic.vert
 */
typedef struct RProbeUBO
{

    struct Align16
    {
        uint32_t val;
        uint32_t padding[3];
    } probe_indices[4];

    uint32_t probe_count;
    uint32_t pad0;
    uint32_t pad1;
    uint32_t pad2;
    
} RProbeUBO;


/**
 * @brief The structure that stores lightmap uvs. 
 * @see ::LIGHTMAP_SSBO
 * @see add_all_meshes_to_buffer()
 */
typedef struct LightmapGPU
{
    vec4 uv;
} LightmapGPU;

/**
 * @brief The structure for the ::LIGHTMAP_SSBO 
 * @see add_all_meshes_to_buffer()
 */
typedef struct LightmapSSBO
{
    
    LightmapGPU * uvs;
    
} LightmapSSBO;

/**
 * @brief The structure for cluster AABB%s for clustered shading. 
 * @see ::CLUSTER_SSBO
 * @see render/init_cluster_aabbs.comp
 */
typedef struct ClusterAABBGPU
{

    vec4 min;
    vec4 max;

} ClusterAABBGPU;

/**
 * @brief The structure that we push clusters to when we cull them in clustered shading. 
 * @see ::CLUSTER_SSBO
 * @see render/cull_clusters.comp
 */
typedef struct ClusterGPU
{
    uint32_t offset;
    uint32_t count;
} ClusterGPU;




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
 * @brief Engine-side sampler version of GLTFAnimationSampler with the field allocated.
 * @see Animation
 * @see GLTFDoc
 */
typedef struct {
    // count is times, elem is values
    int count;        
    float *times;     

    int elem_count;   
    float *values;    
    AnimationInterpolation interpolation;
} AnimationSampler;


typedef struct GLTFAnimationChannel GLTFAnimationChannel;
/**
 * @brief The structure of an Skeletatal Animation loaded in from GLTFAnimation.
 * @see GLTFAnimation
 * @see GLTFDoc
 */
typedef struct {
    
    char name[256];
    int asset_id;
    int sampler_count;
    AnimationSampler * samplers;
    int channel_count;
    GLTFAnimationChannel * channels;
    
} Animation;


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


struct MeshNode;
struct GLTFSkin;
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
 * @brief Simply the size we use to allocate the ::INSTANCE_VBO (unused).
 */
typedef struct InstanceData
{

    mat4 model;
    ivec2 point_lights;
    ivec2 directional_lights;
    ivec2 spot_lights;
    int skin_offset;
    
} InstanceData;

/**
 * @brief The structure used to sort unique submeshes by materials, and shaders in the main render pass.
 * @see create_and_sort_draw_commands()
 * @see upload_instance_data()
 * @todo Possibly sort 128 keys instead of 64
 */
typedef struct DrawCommand
{

    uint8_t gbuffer_shader;            /**<The shader for the ::DEPTH_PRE_PASS_SHADER.*/
    uint8_t fwd_shader;                /**<The shader in ::DYNAMIC_SHADER.*/
    uint8_t material;                  /**<The Material ID into Globals.materials.*/
    uint8_t opaque;                    /**<How opaque a Material is.*/
    uint8_t static_mesh;               /**<If it is a static mesh.*/
    uint16_t mesh_id;                  /**<The Mesh.*/
    uint16_t skin_offset;              /**<The offset into ::JOINT_SSBO.*/

    /**
     * @name Light Offsets
     * @brief The offsets and counts into the Light arrays based on which are effecting this MeshNode.
     * @{
     */
    uint16_t point_light_offset;       
    uint16_t point_light_count;        
    uint16_t directional_light_offset; 
    uint16_t directional_light_count;  
    uint16_t spot_light_offset;        
    uint16_t spot_light_count;         
    /** @} */

    uint32_t start_index;              /**<Where the indices / vertices start for this SubMesh in ::MAIN_VBO.*/
    uint32_t index_count;              /**<How many indices in this SubMesh.*/
    uint32_t lm_offset;                /**<Lightmap offset into ::LIGHTMAP_DATA / ::LIGHTMAP_SSBO.*/
    uint32_t mn_id;                    /**<The MeshNode.*/
    uint32_t sm_id;                    /**<The SubMesh.*/
    uint32_t array_offset;             /**<The offset into ::INDIRECT_ARRAYS_COMMAND_BUFFER.*/
    uint32_t element_offset;           /**<The offset into ::INDIRECT_ELEMENTS_COMMAND_BUFFER.*/
    uint64_t sort_key;                 /**<The key that is sorted in create_and_sort_draw_commands().*/
    mat4 matrix;                       /**<The transformation matrix of the MeshNode.*/
    
} DrawCommand;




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

/**
 * @brief A workspace used for EPA during collision detection. 
 * @see epa()
 * @see physics/GJK.c
 * @see CollisionPoints
 */
typedef struct EPAWorkspace
{

    SupportVertex vertices[MAX_EPA_VERTICES];                 /**<The vertices of the current polyhedron.*/
    size_t vertices_count;                                    /**<The amount of vertices.*/
    MeshFace faces[MAX_EPA_FACES];                            /**<The faces of the current polyhedron.*/
    size_t faces_count;                                       /**<The amount of faces.*/
    int indices[MAX_EPA_INDICES];                             /**<Indices into EPAWorkspace.faces that describe which faces are still used (when faces are removed they are simply deleted from this array).*/
    size_t indices_count;                                     /**<The amount of current faces.*/
    HorizonEdge horizon_edges[MAX_EPA_HORIZON_EDGES];         /**<The amount of unique edges that are not shared between visible faces.*/
    size_t horizon_edges_count;                               /**<The amount of horizon edges.*/
    int horizon_counts[MAX_EPA_HORIZON_COUNTS];               /**<The amount of times each horizon edge appears (if it only appears once then it is evaluated).*/
    size_t horizon_counts_count;                              /**<The amount of horizon counts.*/
    int visible_faces_indices[MAX_EPA_VISIBLE_FACES_INDICES]; /**<The faces that are visibile from the newest SupportVertex.*/
    size_t visible_faces_count;                               /**<The amount of visible faces found.*/
    
} EPAWorkspace;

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
 * @brief The BVH for Light%s. 
 * @see init_light_bvh()
 * @see bake_lightmap()
 */
typedef struct LightBVH
{

    Vector nodes;         /**<Each node of the BVH.*/
    size_t * indices;     /**<The indices sorted when initialized.*/
    size_t indices_count; /**<The amount of indices on init (some lights are omitted).*/
    Vector lights;        /**<The Light%s that were created (emissive triangles become ::AREA_LIGHT%S).*/
    
} LightBVH;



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
 * @brief All of these track slider states in the editor UI so that Undo%s with current values can be pushed when sliders start.
 * @addtogroup editor_group
 * @{
 */
typedef struct MainEditorMenu
{

    NKSlider res_width;
    NKSlider res_height;

    NKSlider focal_length;
    NKSlider fstop;
    NKSlider sensor_height;
    NKSlider blur_radius;

} MainEditorMenu;

typedef struct LightEditorMenu
{
    
    NKSlider color_r;
    NKSlider color_g;
    NKSlider color_b;

    NKSlider x;
    NKSlider y;
    NKSlider z;

    NKSlider rx;
    NKSlider ry;
    NKSlider rz;

    NKSlider intensity;
    NKSlider threshold;
    
    NKSlider cone_angle;
    NKSlider penumbra;
    
    NKSlider light_type;

    NKSlider mfactor;

    NKSlider mfactor_enabled;

    NKSlider texels_per_unit;
    
    NKSlider lm_iterations;
    NKSlider probe_iterations;
    NKSlider ao_iterations;
    NKSlider ao_threshold;

    NKSlider lm_aabbx;
    NKSlider lm_aabby;
    NKSlider lm_aabbz;

    NKSlider aabbe_x;
    NKSlider aabbe_y;
    NKSlider aabbe_z;

    NKSlider rp_aabbx;
    NKSlider rp_aabby;
    NKSlider rp_aabbz;

    NKSlider rp_aabbe_x;
    NKSlider rp_aabbe_y;
    NKSlider rp_aabbe_z;
    
    NKSlider rp_fade_x;
    NKSlider rp_fade_y;
    NKSlider rp_fade_z;
    
    NKSlider rp_capposx;
    NKSlider rp_capposy;
    NKSlider rp_capposz;

    NKSlider center_pos;
    
} LightEditorMenu;

typedef struct LProbeEditorMenu
{

    NKSlider OBB_sliders[9];
    
} LProbeEditorMenu;

typedef struct AProbeEditorMenu
{

    NKSlider iterations;
    NKSlider bounces;

    NKSlider volume;
    NKSlider wet;
    
    NKSlider aportal_pos[3];
    
    NKSlider emitter_pos[3];
    NKSlider emitter_vol;
    
    NKSlider apv_res[3];
    
    NKSlider OBB_sliders[9];
    
} AProbeEditorMenu;

typedef struct UIElementEditorMenu
{

    NKSlider x;
    NKSlider y;
    NKSlider z;

    NKSlider sx;
    NKSlider sy;

    NKSlider radius;
    NKSlider angle;

    NKSlider sizex;
    NKSlider sizey;

    NKSlider layer;
    
    NKSlider color;

    NKSlider fill;
    
    NKSlider shadow_dist;
    NKSlider shadow_dirx;
    NKSlider shadow_diry;

    NKSlider cpadl;
    NKSlider cpadr;
    NKSlider cpadu;
    NKSlider cpadd;
    NKSlider cpad;
    NKSlider cscrollx;
    NKSlider cscrolly;

    
    NKSlider sliderx;
    NKSlider slidery;
    
    NKSlider slidermin;
    NKSlider slidermax;
    
    NKSlider sliderlen;

    NKSlider sliderscrollscale;
    
} UIElementEditorMenu;

typedef struct AssetInstanceEditorMenu
{
    
    NKSlider model[10];
    
} AssetInstanceEditorMenu;

typedef struct MeshNodeEditorMenu
{
    
    NKSlider model[10];
    
} MeshNodeEditorMenu;

typedef struct TextBoxEditorMenu
{

    NKSlider translation;
    NKSlider angle;
    NKSlider scale;
    NKSlider text_size;
    NKSlider layer;
    NKSlider color;
    NKSlider fill;
    NKSlider shadow_dist;
    NKSlider shadow_dirx;
    NKSlider shadow_diry;
    
    
} TextBoxEditorMenu;

/** @} */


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
