/**
 * @file GJK.h
 * @brief GJK and EPA collision resolution.
 */

#ifndef GJK_H
#define GJK_H

#include "core/engine_types.h"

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
 * @brief GJK polytope construction based on A and B (which can be any CollisionType), calls EPA internally.
 * @anchor collision_anchor
 * @see epa()
 * @see support_diff()
 * @see find_next_direction()
 * @details
 * \begin{align}
 * v &= \begin{bmatrix} 0 \\\\ 0\\\\ 1 \end{bmatrix}\\\\
 * c &= 0 \\\\
 * & \text{while } c = 0 \text{:} \\\\   
 * & \quad p = S(A, B) \\\\
 * & \quad c = \text{DNE}, & \text{if } p \cdot v \leq 0 \text{ or } p \in s.\\\\
 * & \quad s \Vert p \\\\ 
 * & \quad v = %D(s, v) \\\\ 
 * & \quad c = 1, & \text{if } v = v_\perp \\\\
 * \end{align}
 * \f$\text{Where } c \text{ is the collision status and s is the simplex.}\f$
 * @param a_cd CollisionData for A.
 * @param b_cd CollisionData for B.
 * @param a_mat Transformation for A.
 * @param b_mat Transformation for B.
 * @param a_inv Inverse transformation for A.
 * @param b_inv Inverse transformation for B.
 * @param collision_points Pointer to the outgoing collision data.
 * @param EW The workspace to conduct EPA in.
 * @returns If collision is detected through EPA.
 */
bool GJK(CollisionData a_cd, CollisionData b_cd, mat4 a_mat, mat4 b_mat, mat4 a_inv, mat4 b_inv, CollisionPoints * collision_points, EPAWorkspace * EW);

#endif
