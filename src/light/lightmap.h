/**
 * @file lightmap.h
 * @brief UV Lightmap setup and baking, ReflectionProbe baking, and lighting ProbeVolume baking.
 */

#ifndef LIGHTMAP_H
#define LIGHTMAP_H


#include "core/engine_types.h"


typedef struct MeshNode MeshNode;
/**
 * @brief ReflectionProb%es used for parallax corrected cubemaps.
 * @remark Located in Globals.scene_data.reflection_probes
 * @see ::GLOBALS
 * @see ::RPROBE_CUBE_MAP_ARRAY
 * @see ::RPROBE_UBO
 */
typedef struct ReflectionProbe
{

    AABB aabb; /**<Bounding box of area.*/
    vec3 fade_margin; /**<The margin to fade between this probe and another.*/
    vec3 capture_pos; /**<The position to capture the cubemap from.*/
    int cubemap_idx; /**<Which cubemap this is linked to.*/
    
} ReflectionProbe;

/**
 * @brief The CPU side structure for Light%s.
 * @see ::Globals.lights
 * @see LightGPU
 * @see upload_lights()
 * @see build_light_bvh()
 */
typedef struct Light
{
    
    vec3 pos; /**<Position of light.*/
    uint32_t entity_id; /**<Entity ID into ::ENTITIES.*/
    
    vec3 dir; /**<Direction for lights that are not #POINT_LIGHT%s.*/
    float cone_angle; /**<Cone angle for #SPOT_LIGHT%s.*/

    vec3 rgb; /**<Color of the light.*/
    float penumbra; /**<Penumbra (opening) for #SPOT_LIGHT%s.*/

    float intensity; /**<The intensity of the Light.*/
    LightType light_type; /**<The type of Light.*/
    float inner_angle; /**<Starting angle for #SPOT_LIGHT%s.*/
    float outer_angle; /**<Outer angle for #SPOT_LIGHT%s.*/

    float radius; /**<The radius of the Light. Computed via copy_light_to_gpu_light()*/
    float threshold; /**<The threshold (how far a light reaches).*/
    AABB area; /**<The physical area of #AREA_LIGHT%s.*/

    bool sm_dirty; /**<If a point light needs a new shadowmap.*/
    uint32_t layer; /**<Which layer a #DIRECTIONAL_LIGHT corresponds to in the ::SHADOW_MAP_FBO.*/

    int mesh; /**<The MeshNode this corresponds to. Used when building light BVH in build_light_bvh().*/
    int tri; /**<The MeshFace this corresponds to. Used when building light BVH in build_light_bvh().*/

    float lum; /**<The luminosity for importance sampling.*/
    float power; /**<The power for importance sampling.*/

    /**
     * @name Area Light Information
     * @brief Vertex data for area lights used in importance sampling and when calling build_light_bvh(). In world space.
     * @{
     */
    vec3 A; 
    vec3 B; 
    vec3 C; 
    vec3 normal; 
    float surface_area; /**<The surface area of the triangle.*/
    /** @} */
    
} Light;

/**
 * @brief The atlas that UVIsland%s are allocated on in LightmapRect%s during UV lightmapping. 
 * @see SceneData.LightmapData
 * @see init_lightmap_atlas()
 * @see allocate_lightmap_rect()
 */
typedef struct LightmapAtlas{

    int width; /**<Width of the atlas.*/
    int height; /**<Height of the atlas.*/
    int block_size; /**<How much to allocate in one rect.*/
    unsigned char *occupied; /**<The map of what is currently occupied by LightmapRect%s.*/
    
} LightmapAtlas;

/**
 * @brief The rects that are slotted into thet LightmapAtlas during UV generation for UV lightmaps. 
 * @see SceneData.LightmapData
 * @see init_lightmap_atlas()
 * @see allocate_lightmap_rect()
 */
typedef struct LightmapRect {

    int u; /**<The width of the rect in UV space.*/
    int v; /**<The height of the rect in UV space.*/
    int w; /**<The width of the rect in pixels.*/
    int h; /**<The height of the rect in piexles.*/
    int padding; /**<How much padding to avoid light leaking.*/
    int success; /**<If the rect was allocated.*/

} LightmapRect;

/**
 * @brief The lightmap UVs stored on UVIsland%s per MeshFace. 
 * @see assign_uvs()
 */
typedef struct {

    vec2 uvs[3];
} LightmapUV;
// typedef vec2 LightmapUV[3]; 


/**
 * @brief The UVIsland%s that are generated from contiguous MeshFace%s with similar planes for UV lightmapping. 
 * @see LightmapData.islands
 * @see assign_uvs()
 * @see build_uv_islands()
 */
typedef struct UVIsland
{

    int mesh_node; /**<The MeshNode this island belongs to.*/
    Vector tris; /**<size_t indices of the MeshFace%s in this island.*/
    vec3 normal; /**<The normal of the island.*/
    LightmapRect rect; /**<The rect that this island allocates.*/
    LightmapUV * uvs; /**<The uvs for each MeshFace on this islands.*/
    bool currently_rasterizing; /**<If we are going to rasterize this island on the next lightmap bake.*/
    bool valid; /**<If this island is valid to rasterize.*/
    vec3 centroid; /**<The centroid of the MeshFace%s on this island.*/
    
} UVIsland;

/**
 * @brief The metadata for the lightmap settings. 
 * @see Globals.scene_data
 * @see assign_uvs()
 * @see build_uv_islands()
 * @see init_lightmap_data()
 */
typedef struct LightmapData
{

    Vector islands;  /**<The UVIsland%s on the current lightmap.*/
    LightmapAtlas atlas; /**<The atlas settings for the lightmap.*/
    GLuint texture_id; /**<The texture ID for the current lightmap.*/
    bool sample_cubemap; /**<Unused - was used to toggle skybox sampling.*/
    
} LightmapData;


/**
 * @brief This bridges from MeshNode%'s MeshFace%s to their respective UVIsland%s. Used when uploading vertices to the GPU. 
 * @see MeshNode
 * @see assign_uvs()
 * @see build_uv_islands()
 * @see add_all_meshes_to_buffer()
 */
typedef struct UVMapping
{

    size_t uv_island; /**<What island inside of LightmapData.islands that this MeshFace refers to.*/
    size_t uv_idx; /**<The UV slot on the UVIsland.*/
    bool valid; /**<If this mapping is valid.*/
    
} UVMapping;
/**
 * @brief Bakes ReflectionProbe%s for the entire scene onto cubemaps on ::RPROBE_CUBE_MAP_ARRAY.
 */
void bake_reflection_probes();

/**
 * @brief Bakes a UV Lightmap based on which UVIsland%s have UVIsland.currently_rasterizing set.
 * @param The LightmapData for the lightmap.
 * @details
 * \begin{align}
 * & V(N) = \left\lbrace \begin{aligned}
 *  & \tau_1, \tau_2 \in \sim \mathcal U [0, 1] \\\\
 *  & \phi = 2 \pi \cot \tau_1 \\\\
 *  & \vec v = \left\lbrack \begin{aligned}
 *   & \cos(\phi) \cdot \sqrt{\tau_2}\\\\
 *   & \sin(\phi) \cdot \sqrt{\tau_2}\\\\
 *   & \sqrt{1 - \tau_2} \\\\
 *  \end{aligned} \right\rbrack \\\\
 *  & \left\lbrace \begin{aligned}
 *   & \begin{aligned}
 *    & T = \begin{bmatrix} 0 \\\\ -1 \\\\ 0 \end{bmatrix}\\\\
 *    & B = \begin{bmatrix} -1 \\\\ 0 \\\\ 0 \end{bmatrix}\\\\
 *   \end{aligned}, & \text{if } N_z < -0.99998796 \\\\ \\\\
 *   & \begin{aligned}
 *    & \alpha = \frac{1}{1+N_z}\\\\
 *    & \beta = -N_x \cdot N_y \cdot \alpha \\\\
 *    & T = \begin{bmatrix} 1 - N_x^2\alpha \\\\ \beta \\\\ -N_x \end{bmatrix}\\\\
 *    & B = \begin{bmatrix} \beta \\\\ 1 - N_y^2\alpha \\\\ -N_y \end{bmatrix}\\\\
 *   \end{aligned}, & \text{otherwise} \\\\ 
 *  \end{aligned} \right\. \\\\ 
 *  & M_n = \begin{bmatrix} T_x & B_x & N_x \\\\ T_y & B_y & N_y \\\\ T_z & B_z & N_z \end{bmatrix}\\\\
 *  & \vec v = M_n \cdot \vec v \\\\
 *  & \frac{\vec v}{||\vec v||}
 * \end{aligned} \right. \\\\
 * O &= p \\\\
 * v &= V(\vec{n})\\\\
 * & \text{for } B \in[0, B_{\text{max}}): \\\\
 * & \quad R(t) = O + t\vec v \\\\
 * & \quad t_{\text{hit}} = \begin{cases}
 * & min({t \ge 0 | R(t) \in \mathcal S }), & \text{if }R(t) \text{ hits }\mathcal S\\\\
 * & \infty, & \text{otherwise}
 * \end{cases} \\\\
 * \end{align}
 */
void bake_lightmap(LightmapData * ld);

/**
 * @brief Frees current LightmapAtlas and UVIsland data and re-initializes the LightmapAtlas array and initializes the UVIsland Vector.
 * @param The LightmapData for the lightmap.
 */
void init_lightmap_data(LightmapData * ld);

/**
 * @brief Adds all current UVIsland%s to the lightmap by allocating LightmapRect%s.
 * @param The LightmapData for the lightmap.
 */
void init_uv_islands(LightmapData * ld);

/**
 * @brief Builds UVIsland%s over a MeshNode by stepping through TriangleAdjacency and stopping when normals become too different.
 * @param The MeshNode to traverse.
 */
void build_uv_islands(MeshNode * mn);

/**
 * @brief Saves a UV lightmap and relevant UVIsland and MeshNode data to binary.
 * @param The LightmapData for the lightmap.
 * @param The path to and name of the file.
 */
void save_lightmap_to_binary(LightmapData * ld, const char * name);

/**
 * @brief Loads a UV lightmap and relevant UVIsland and MeshNode data fro, binary.
 * @param The LightmapData for the lightmap.
 * @param The path to and name of the file.
 * @warning This does not currently free the current UVIsland%s on load.
 */
void load_lightmap_from_binary(LightmapData * ld, const char * name);

/**
 * @brief Loads a UV lightmap and relevant UVIsland and MeshNode data fro, binary.
 * @param The LightmapData for the lightmap.
 * @param The path to and name of the file.
 * @warning This does not currently free the current UVIsland%s on load.
 */
void bake_lighting_probe_volume(ProbeVolume * pv);

/**
 * @brief Resets current LPV%s from their slots in SceneData.LOADED_LIGHTING_PV.
 */
void reset_lighting_pvs();

/**
 * @brief Determines which LPV%s we may need to replace due to distance to new ones.
 */
void check_lighting_pv();

/**
 * @brief Regenerates lightmap texels: re-inits LightmapData, then builds UVIsland%s, then calls add_all_meshes_to_draw_buffer.
 */
void LM_regenerate_texels();

/**
 * @brief Allocates texels for MeshNode%s that don't have UVIsland%s generated yet. Used when loading a binary that does not include certain MeshNode%s.
 */
void LM_allocate_empty_mns();

#endif
