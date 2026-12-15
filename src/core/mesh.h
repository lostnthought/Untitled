
/**
 * @file mesh.h
 * @brief Mesh functions that modify and initialize Mesh data.
 */
#ifndef MESH_H
#define MESH_H

#include "core/engine_types.h"

struct UVMapping;
/**
 * @brief Convex Hulls that are generated via incremental hull for non-static meshes. Used for collision.
 * @see Mesh
 * @see init_mesh()
 * @ingroup physics_group
 */
typedef struct ConvexHull
{

    Vector vertices; /**<Point%s that initially copy the Mesh vertices but then are deduplicated and modified in incremental_hull().*/
    Vector faces; /**<MeshFace%s that initially copy the Mesh faces but then are modified in incremental_hull().*/
    Vector hull_faces; /**<HullFace%s that are generated after incremental_hull() that combine contiguous triangles into singular faces. Used for manifold clipping.*/
    vec3 centroid; /**<The center of the hull.*/
    AABB aabb; /**<The bounding box of the hull.*/

} ConvexHull;

/**
 * @brief Groups of contiguous triangles with the same plane that are combined via jarvis marching.
 * @see compute_hull_faces()
 * @see compute_mesh_hulls()
 * @ingroup physics_group
 */
typedef struct TriangleGroup {

    vec3 normal; /**<The group's normal.*/
    vec3 ref_point; /**<A point on the plane.*/
    Vector indices; /**<size_t indices of each MeshFace that indexes into ConvexHull.faces.*/

} TriangleGroup;
/**
 * @brief MeshNode%s that describe the position of Mesh%es, GLTF nodes for GLTFAnimation%s, or hold references to other MeshNode%s.
 * @see Mesh
 * @see Entity
 * @see PhysicsComponent
 * @see GLTFSkin
 * @see Globals
 */
typedef struct MeshNode {
    
    char name[256];  /**<The name generated on loading from file.*/
    bool active;     /**<If the MeshNode can be effected.*/
    bool free;       /**<If the MeshNode can be replaced.*/
    size_t id;       /**<The ID inside of Globals.mesh_nodes.*/
    size_t local_id; /**<The ID local to the original file structure.*/
    /**
     * @name Transformation Fields
     * @brief Builds the TRS for the node within the node graph.
     * @{
     */
    vec3 translation;
    vec4 rotation;
    vec3 scale;
    mat4 local_matrix;
    mat4 global_matrix;
    /** @} */

    int mesh;                        /**<The Mesh it references.*/
    int asset;                       /**<The Asset it comes from.*/
    int asset_instance;              /**<The AssetInstance it belongs to.*/
    int skin;                        /**<The GLTFSkin it controls.*/
    uint32_t skin_offset;            /**<The offset into the ::JOINT_SSBO, comes from DrawCommand.*/

    int parent;                      /**<The parent to this node, a global index into Globals.mesh_nodes.*/
    /**
     * @todo Remove this static array and replace it with a safer memory system for larger node graphs.
     */
    int children[MAX_NODE_CHILDREN]; /**<The children to this node, a global index into Globals.mesh_nodes.*/
    int child_count;                 /**<The amount of children.*/

    bool static_mesh;                /**<If this mesh is static (DrawArrays) or dynamic (DrawElements), used to indicate Lightmap status.*/

    size_t offset;                   /**<Offset into the ::MAIN_VBO.*/
    size_t count;                    /**<Count of vertices pushed into the ::MAIN_VBO.*/


    /**
     * @name Light Frame Data
     * @brief Per frame offsets and counts for nearby Light%s.
     * @todo Get rid of the point light stuff, no longer needed.
     * @{
     */
    size_t point_light_offset;
    size_t point_light_count;
    size_t directional_light_offset;
    size_t directional_light_count;
    size_t spot_light_offset;
    size_t spot_light_count;
    /** @} */

    bool skip_directional_uv_lighting; /**<Skips directional Light%s and rays go through them. Not in use.*/
    struct UVMapping * uv_map;                /**<The mapping between MeshNode%s and UVIsland%s for uv lightmapping.*/

    /**
     * @name SubMesh Rendering IDs
     * @brief Indices that correspond to DrawCommand%s and MeshNodeDataGPU used during upload_instance_data() for MDI.
     * @todo Expand SubMesh count, handle memory otherwise, and define it.
     * @{
     */
    uint32_t mesh_data_id[32];
    uint32_t command_id[32];
    /** @} */
    
    Entity * ent;                 /**<The Entity this MeshNode refers to (all children point to the same Entity as parent).*/
    CollisionType collision_type; /**<The type of collision to apply for the PhysicsComponent that may not have been created yet.*/
    PhysicsType physics_mode;     /**<The type of physics to apply for the PhysicsComponent that may not have been created yet.*/
    PhysicsComponent * pc;        /**<The physics controller initialized based on data from this MeshNode.*/

    /**
     * @brief The AABB of the MeshNode and its children.
     * @note This is used for PhysicsComponents on MeshNode%s without Mesh%es.
     */
    AABB aabb;
        
} MeshNode;

/**
 * @brief Sections of Mesh%es that are divided based on Material for batching and DrawCommand ordering purposes.
 * @see Mesh
 * @see MeshNode
 * @see load_gltf()
 * @see add_all_meshes_to_buffer()
 */
typedef struct SubMesh
{
    
    size_t material;     /**<The Material.*/
    size_t first_vertex; /**<The first Point in Mesh.vertices that this SubMesh refers to.*/
    size_t vertex_count; /**<The amount of Point%s that this SubMesh refers to.*/
    size_t first_index;  /**<The first index that this SubMesh refers to (Mesh.tris count * 3).*/
    size_t index_count;  /**<The amount of indices that this SubMesh refers to: Mesh.tris -> MeshFace.indices.*/
    size_t lm_offset;    /**<The starting index in ::LIGHTMAP_DATA that this SubMesh points to.*/
    size_t draw_offset;  /**<Currently the same index as SubMesh.lm_offset.*/
    size_t command_id;   /**<The DrawCommand this is assigned to.*/
    size_t mesh_data_id; /**<The MeshNodeDataGPU this is assigned to.*/

} SubMesh;

/**
 * @brief Adjacent triangles for each MeshFace on a Mesh.
 * @see build_adjacency_map()
 * @see walk_coplanar_adjacency()
 */
typedef struct TriangleAdjacency
{
    Vector adjacent_indices; /**<size_t indices.*/
    
} TriangleAdjacency;

/**
 * @brief A Mesh with geometry data that is either initialized as static or dynamic and split into SubMesh%es.
 * @see MeshNode
 * @see Globals
 * @see init_mesh()
 */
typedef struct Mesh
{

    char name[256];   /**<The Mesh name assigned on load.*/
    size_t id;        /**<The ID into Globals.meshes.*/
    size_t asset_id;  /**<The Asset ID into Globals.assets.*/
    bool bvh_prim;    /**<This Mesh has a BVH computed.*/
    bool static_mesh; /**<This Mesh is static and must create a BVH or if not it must perform incremental_hull.*/
    AABB aabb;        /**<The AABB of the mesh.*/

    size_t offset; /**<The offset into ::MAIN_VBO.*/
    size_t count;  /**<The count pushed into ::MAIN_VBO.*/

    /**
     * @name Geometry
     * @brief Geometry vectors that are initialized when loading from file and on incremental hull.
     * @{
     */
    Vector submeshes; /**<The SubMesh%es split via Material%s.*/
    Vector hulls;     /**<The ConvexHull%s generated if this Mesh is dynamic.*/
    Vector vertices;  /**<The Point%s.*/
    Vector tris;      /**<The MeshFace%s.*/
    /** @} */

    TriangleAdjacency * tri_adjacency; /**<Adjacent triangles allocated per MeshFace.*/

    /**
     * @name BVH
     * @brief BVH fields filled if this Mesh is static.
     * @todo We may be able to remove tri_aabbs.
     * @{
     */
    size_t * bvh_indices; /**<Indices for the BVH, sorted as the BVH is generated.*/
    Vector nodes;         /**<BVHNode%s.*/
    Vector tri_aabbs;     /**<AABB%s for each triangle inside of this Mesh.*/
    /** @} */
    
} Mesh;


/**
 * @brief Finds a Mesh inside of Globals.meshes via string.
 * @param name The name to compare.
 * @returns The index of the mesh.
 * @warning Returns -1 on failure.
 */
int find_mn_by_name(char name[256]);
/**
 * @brief Builds a map of TriangleAdjacency over adjacent MeshFace%s on the Mesh.
 * @param mesh The Mesh to build over.
 */
void build_adjacency_map(Mesh * mesh);

/**
 * @brief Deduplicates vertices.
 * @param in_verts The vec3%s of the ConvexHull.
 * @param faces The MeshFace%s of the ConvexHull.
 */
void deduplicate(Vector * in_verts, Vector * faces);

/**
 * @brief Deduplicates vertices.
 * @param in_verts The vec3%s of the ConvexHull.
 * @param faces The MeshFace%s of the ConvexHull.
 */
void incremental_hull(ConvexHull * hull);

/**
 * @brief Combines contiguous triangles with same normals into one face. Important for more efficient physics / manifold clipping.
 * @param in_verts The vec3%s of the ConvexHull.
 * @param faces The MeshFace%s of the ConvexHull.
 */
void compute_mesh_hulls(ConvexHull * hull);

#endif
