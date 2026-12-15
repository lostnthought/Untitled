/**
 * @file render.h
 * @brief The main render pass, data GPU uploads, and SSBO management.
 */
#ifndef RENDER_H
#define RENDER_H

#include "core/engine_types.h"
#include "ui/ui.h"


struct Light;
struct Camera;
typedef struct Mesh Mesh;
typedef struct MeshNode MeshNode;


/**
 * @brief The Materials parsed in from scene files that determine rendering pipeline setup, uploads, and ordering. 
 * @see MaterialGPU
 */
typedef struct Material
{

    char name[256]; /**<The Material path.*/
    int fwd_shader; /**<The corresponding forward rendering shader branch in ::DYNAMIC_SHADER.*/
    int gbuffer_shader; /**<The corresponding gbuffer rendering shader branch in ::DEPTH_PRE_PASS_SHADER or ::DEPTH_PRE_PASS_SHADER_MSAA.*/
    /**
     * @name Color and PBR Factors
     * @brief Factors used to change color and Material properties during rendering.
     * @{
     */
    vec4 ka; /**<Ambient.*/
    vec4 kd; /**<Diffuse.*/
    vec4 ks; /**<Specular (unused).*/
    vec4 ke; /**<Emissive.*/
    float metallic;
    float roughness;
    float ao_strength;
    float emissive_strength;
    /** @} */

    float absorption_coefficients[AUDIO_NUM_BANDS]; /**<How much audio is absorbed when hitting this Material.*/
    float scattering_coefficients[AUDIO_NUM_BANDS]; /**<How much audio specularly reflects when hitting this Material.*/

    /**
     * @name Texture Indices
     * @brief Texture indices into Globals.images.
     * @{
     */
    int diffuse_tex;
    int normal_tex;
    int emissive_tex;
    int arm_tex;
    int ao_tex;
    int mr_tex;
    /** @} */

    float normal_scale; /**<Unused - Used to determine how much of the texture normal to use.*/
    AlphaMode alpha_mode; /**<Determines transparency.*/
    float alpha_cutoff; /**<Used to discard transparent Material%s.*/

    
    bool double_sided; /**<If we should disable backface culling.*/
    bool override_transparent; /**<If we are overriding transparency of this Material.*/
    bool override_arm; /**<If we override the ARM texture and bind a dummy instead.*/
    
} Material;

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
/**
 * @brief Binds SSBOs required for baking.
 */
void bind_baking_ssbos();

/**
 * @brief Unbinds SSBOs required for baking.
 */
void unbind_baking_ssbos();

/**
 * @brief Binds SSBOs required for rendering.
 */
void bind_render_ssbos();

/**
 * @brief Transfers an AABB to DebufVertex for a wireframe (GL_LINES).
 * @param out The outgoing vertices.
 * @param aabb The input AABB.
 * @todo Make a matrix transform instead of an offset. Or instance the AABBs and transform on the GPU.
 */
void aabb_to_vertices(DebugVertex * out, AABB * aabb);

/**
 * @brief Adds Mesh AABB%s for each MeshNode child recursively to ::DEBUG_LINES.
 * @param mn The MeshNode root.
 */
void render_mesh_aabbs_from_root(MeshNode * mn);

/**
 * @brief Uploads Material data to the GPU as MaterialGPU.
 */
void upload_material_data();

/**
 * @brief Transfers a Light to a LightGPU.
 * @param l The light to copy from.
 * @param lgpu The target GPU light.
 */
void copy_light_to_gpu_light(LightGPU * lgpu, struct Light * l);

/**
 * @brief Uploads all current Light%s inside of Globals.lights to the GPU in a triple buffered ::LIGHT_SSBO.
 */
void upload_lights();

/**
 * @brief Adds a single Mesh to the ::MAIN_VBO.
 * @param m The Mesh to add.
 * @param layout The VertexLayout whose offset and counts during Mesh addition.
 */
void add_mesh_to_buffer(Mesh * m, VertexLayout * layout);

/**
 * @brief Adds all Mesh%es that have valid MeshNode%s.
 * @param layout The layout to use (::MAIN_VAO).
 * @critial Decide if we should upload ALL Mesh%es instead of just MeshNode%s here so that we can separate the two.
 */
void add_all_meshes_to_buffer(VertexLayout * layout);

/**
 * @brief Adds a TextBox to a vertex and index buffer, to be uploaded to ::TEXT_VBO and ::TEXT_EBO.
 * @param tvs The out vertex Vector.
 * @param tis The out index Vector.
 * @param tb The TextBox to upload.
 * @param current_box The index within the entire buffer, meaning a running count through each individual UIMenu%s.
 * @todo This current_box variable makes it so we can never reorder our ::TEXT_BOX_SSBO or else every vertex will be pointing to the wrong data. Resolve this.
 */
void add_text_box(Vector * tvs, Vector * tis, TextBox * tb, int current_box);

/**
 * @brief Adds all TextBox%es to ::TEXT_VBO and iterates through each character to push indices to ::TEXT_EBO.
 * @note This function is currently called on TextBox text change. Text should always be pre-loaded because this should not be called during "game-time."
 */
void add_all_text_boxes_to_draw_buffer();

/**
 * @brief Creates all DrawCommand%s based on unique SubMesh%es and sorts them via DrawCommand.sort_key.
 * @param dc_cnt The output count of DrawCommand%s.
 * @param dcs The output DrawCommand%s.
 */
void create_and_sort_draw_commands(int * dc_cnt, DrawCommand * dcs);

/**
 * @brief Uploads per-frame data to GPU and renders main render pass to a target FBO (omits Text, UI, and postprocessing that occurs after).
 * @param rprobe_cam The Camera to upload for the ::CAM_UBO.
 * @param render_fbo The main target FBO.
 * @param render_width The width of the target FBO.
 * @param probe_bake If this is baking ReflectionProbe%s. This flag controls if ReflectionProbe%s are sampled so that there is no accumulation.
 * @note This is used by the main pass and the ReflectionProbe cubemap rendering.
 */
void render_to_cubemap_face(struct Camera * rprobe_cam, GLuint render_fbo, int render_width, int render_height, bool probe_bake);

/**
 * @brief The main render pass. Calls render_to_cubemap_face() and then renders wireframes, text, ui, and postprocessing.
 */
void render();







#endif
