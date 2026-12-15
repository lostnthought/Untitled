/**
 * @file physics.h
 * @brief PhysicsComponent impulse resolution and collision detection and acceleration structure traversal.
 */

#ifndef PHYSICS_H
#define PHYSICS_H

#include "core/engine_types.h"


/**
 * @brief Initializes a PhysicsComponent.
 * @param mesh_node The top-most MeshNode this corresponds to.
 * @param pc Pointer to the PC to initialize.
 * @param ai_aabb The AABB over the entire AssetInstance (unused).
 * @param collision_type Indicates what to use for collision detection.
 * @param physics_type Indicates what to compute during impulse resolution.
 * @note Uses an AABB to determine collision. If the MeshNode refers to a Mesh, then it uses that AABB. Else, it uses the MeshNode AABB, which recursively includes all children MeshNode%s.
 */
void init_PC(int mesh_node, PhysicsComponent * pc, AABB ai_aabb, CollisionType collision_type, PhysicsType physics_type);

/**
 * @brief The main PhysicsComponent loop that determines velocity, solves collisions, then integrates position.
 * @anchor physics_anchor
 * @see PC_traverse_collision_bvh()
 * @details
 * \begin{align}
 * & \text{Def:} \\\\
 * & \quad v = \text{Velocity} \\\\
 * & \quad G = \text{Gravity} \\\\
 * & \quad \omega = \text{Angular Velocity} \\\\
 * & \quad p = \text{Position} \\\\
 * & \quad r = \text{Rotation} \\\\
 * & \quad s = \text{Scale} \\\\
 * & \quad c = \text{Center of Mass} \\\\
 * & \quad \mathit{IIA, IIW} = \text{Inverse Inertia} \\\\
 * & \quad M = \text{Transformation} \\\\
 * & \text{Let } C = \text{ all valid %PhysicsComponents and } B = \text{ all valid %Manifolds} \\\\
 * a(c) &= \begin{cases}
 * v &= (v - G \cdot \Delta t) \cdot \beta \\\\
 * \omega &= \omega_{n} \cdot \alpha
 * \end{cases} \\\\
 * C\prime &= a(C) = \lbrace a(x) | x \in C\rbrace \\\\
 * q(Q) &= \begin{cases} \begin{bmatrix}
1 - 2Q_y^2 - 2Q_z^2 & 2Q_xQ_y - 2Q_wQ_z & 2Q_xQ_z + 2Q_wQ_y \\\\
2Q_xQ_y + 2Q_wQ_z & 1 - 2Q_x^2 - 2Q_z^2 & 2Q_yQ_z - 2Q_wQ_x \\\\
2Q_xQ_z - 2Q_wQ_y & 2Q_yQ_z + 2Q_wQ_x & 1 - 2Q_x^2 - 2Q_y^2
\end{bmatrix} \end{cases} \\\\
 * t(c) &= \begin{cases}
 * p = p + v\Delta t \\\\
 * \theta = || \omega || \cdot \Delta t \\\\
 * \left\. \begin{cases}
 * k = \frac{\omega}{||\omega||}\\\\
 * Q = \begin{pmatrix} k_x \cdot \sin \frac{\theta}{2}, k_y \cdot \sin \frac{\theta}{2}, k_z \cdot \sin \frac{\theta}{2}, \cos \frac{\theta}{2} \end{pmatrix}\\\\
 * r = \frac{Q r}{||Q r||}\\\\
 * \end{cases}\right\rbrace, & \text{if } \theta \gt 0 \\\\
 * M = \text{TRS}(p, r, s) \\\\
 * R = q(r) \\\\
 * \mathit{IIW} = (R \cdot IIA) \cdot R \\\\  
 * \mathit{%AABB}_{tr} = \mathit{%AABB} \cdot M
 * \end{cases} \\\\
 * t(C\prime) &= \lbrace t(x) | x \in C\prime\rbrace \\\\
 * L(c) &= \begin{cases}
 * \text{for } y = 0 \text{ to } C_{\text{max}} - 1: \\\\ 
 * \quad B[c_{i}, t(C\prime)[y]_{i}] = \mathit{%AABB}_{tr}(c) \cap \mathit{%AABB}_{tr}(t(C\prime)[y]),  & \text{if } \mathit{%AABB}_{tr}(c) \cap \mathit{%AABB}_{tr}(t(C\prime)[y]) \neq \emptyset \\\\
 * \end{cases} \\\\
 * B &= \lbrace L(x) | x \in t(C\prime)\rbrace \\\\
 * f(n, c_a, c_b) &= \begin{cases}
 * R = l \times n \\\\
 * I = \mathit{IIW} \cdot R  \\\\
 * T = I \times l  \\\\
 * \psi = n \cdot T \\\\
 * \frac{1}{m_a} + \frac{1}{m_b} + \psi_a + \psi_b \\\\
 * \end{cases} \\\\
 * H(b) &= \begin{cases}
 * p_i = a \cap b \\\\
 * \text{Where } p_i = \text{ simultaneously the penetration of } b_a \text{ into } b_b \text{ and also } b_b \text{ into }  b_a \\\\
 * \mathcal P = M \begin{bmatrix} p_{ix} \\\\ p_{iy} \\\\ p_{iz} \\\\ 1\end{bmatrix} \\\\ 
 * \mathcal M = M \begin{bmatrix} c_x \\\\ c_y \\\\ c_z \\\\ 1\end{bmatrix} \\\\ 
 * l = \mathcal P - \mathcal M \\\\ 
 * V = v - \omega \times l \\\\ 
 * \phi = V_a - V_b \\\\
 * \mathcal L = \vec \phi \cdot \vec N \\\\
 * \text{when } \mathcal L \in (-\infty, 0)\text{:} \\\\
 * \quad K = f(\vec N, b_a, b_b) \\\\
 * \quad J = \frac{-(1 + \mathcal{R}) \cdot \mathcal L}{K} \\\\
 * \quad B_{F}\prime = \max(B_F + J, 0) \\\\
 * \quad J_F = B_F\prime - B_F \\\\
 * \quad F_\parallel = J_F \vec{N} \\\\
 * \quad v = v \pm F_\parallel \frac{1}{m} \\\\
 * \quad \omega = \omega + \mathit{IIW} \cdot (l \times \pm F_\parallel) \\\\ 
 * \quad V = V + \omega \times l \\\\
 * \quad \phi = V_a - V_b \\\\
 * \quad \mathcal L = \vec \phi \cdot \vec N \\\\
 * \quad V_t = \phi - \mathcal L \vec N \\\\
 * \quad V_l = || V_t || \\\\
 * \quad \text{when } V_l \in (0, \infty)\text{:} \\\\
 * \qquad \hat t = \frac{V_t}{V_l} \\\\
 * \qquad K = f(\hat t, b_a, b_b) \\\\
 * \qquad J_t = \frac{-(\phi \cdot \hat t)}{K} \\\\
 * \qquad \gamma = \mu_a B_F \\\\
 * \qquad B_T\prime = \min(\max(B_T + J_t, -\gamma), \gamma) \\\\
 * \qquad J_{tF} = B_T\prime - B_T \\\\
 * \qquad F_\perp = J_{tF} \hat t \\\\
 * \qquad v = v \pm F_\perp \frac{1}{m} \\\\
 * \qquad \omega = \omega + \mathit{IIW} \cdot (l \times \pm F_\perp) \\\\
 * \end{cases} \\\\
 * & \text {Where } \pm \text{ relates even and opposite forces and where H(b) modifies both respective bodies in } C\prime \\\\
 * H(B) &= \lbrace H(x) | x \in B\rbrace \\\\
 * C\prime\prime &= t(C\prime) = \lbrace t(x) | x \in C\prime\rbrace \\\\
 * S(b) &= \begin{cases}
 * p = M \begin{bmatrix} p_x \\\\ p_y \\\\ p_z \\\\ 1\end{bmatrix} \\\\ 
 * d = p_a - p_b \\\\
 * s = d \cdot \vec N \\\\
 * u = \begin{cases}
 * \left. \begin{bmatrix} 0 \\\\ 0 \\\\ 1 \end{bmatrix}\right\rbrace, & \text{if } \vec{N}_z \lt 0.9\\\\
 * \left. \begin{bmatrix} 1 \\\\ 0 \\\\ 0 \end{bmatrix}\right\rbrace, & \text{otherwise}
 * \end{cases} \\\\
 * T = \frac{u \times \vec N}{|| u \times \vec N||} \\\\
 * D = d \cdot T \\\\
 * B \setminus \lbrace b \rbrace,  & \text{ if } s \gt 0.01 \text{ or } D \gt 0.01
 * \end{cases} \\\\
 * B\prime &= S(B) = \lbrace S(x) | x \in B\rbrace \\\\
 * \end{align}
 */
void update_physics_components();

/**
 * @brief Solves an impulse for a Player PhysicsComponent against another PhysicsComponent.
 * @param pcA The Player PhysicsComponent.
 * @param pcB The B PhysicsComponent.
 * @param p The input CollisionPoints that describe the collision penetration.
 */
void player_resolve_impulse(PhysicsComponent * pcA, PhysicsComponent * pcB, CollisionPoints * p);

/**
 * @brief Solves an impulse for a Player PhysicsComponent against a static Mesh.
 * @param pcA The Player PhysicsComponent.
 * @param p The input CollisionPoints that describe the collision penetration.
 */
void player_resolve_impulse_static(PhysicsComponent * pcA, CollisionPoints * p);

/**
 * @brief Solves an impulse for a PhysicsComponent against a static Mesh.
 * @param pcA The PhysicsComponent.
 * @param p The input CollisionPoints that describe the collision penetration.
 * @param p The input CollisionPoints that describe the collision .
 */
void PC_resolve_impulse_static(PhysicsComponent * pcA, CollisionPoints * p);

/**
 * @brief Solves an impulse for a PhysicsComponent against another.
 * @param pcA The A PhysicsComponent.
 * @param pcB The B PhysicsComponent.
 * @param p The input CollisionPoints that describe the collision penetration.
 */
void PC_resolve_impulse(PhysicsComponent * pcA, PhysicsComponent * pcB, CollisionPoints * p);

/**
 * @brief Calculates the mat3 IIA for a PhysicsComponent, using AABB bounds and mass.
 * @returns The inverse inertia matrix.
 */
mat3 calc_inverse_inertia(PhysicsComponent * pc);

#endif
