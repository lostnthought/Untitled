/**
 * @file gltf.h
 * @brief GLTF parsing related utilities and important initialization data for Mesh%es, MeshNode%s, and Material%s.
 */

#ifndef GLTF_H
#define GLTF_H

#include <core/engine_types.h>

/**
 * @brief The structure for Material%s when loaded in from file.
 * @see Material
 * @see GLTFDoc
 */
typedef struct GLTFMaterial {

    char name[64];

    float base_color_factor[4];
    float metallic_factor;     
    float roughness_factor;    
    float emissive_factor[3];  
    
    int base_color_tex; 
    int metallic_roughness_tex;
    int normal_tex;            
    int occlusion_tex;         
    int emissive_tex;          
    
    float normal_scale;       
    float occlusion_strength; 
    
    AlphaMode alpha_mode;
    float alpha_cutoff;       
    bool double_sided;

    float absorption_coefficients[AUDIO_NUM_BANDS];
    float scattering_coefficients[AUDIO_NUM_BANDS];

    float emissive_strength;
    int fwd_shader;
    int gbuffer_shader;
    bool override_transparent;

} GLTFMaterial;

/**
 * @brief The raw bytes of a GLTF file.
 * @see GLTFDoc
 */
typedef struct {

    char *uri;
    int byteLength;
    unsigned char *data;

} GLTFBuffer;

/**
 * @brief The views of a GLTF file.
 * @see GLTFDoc
 */
typedef struct {
    int buffer;
    int byteOffset;
    int byteLength;
    int byteStride;
} GLTFBufferView;

/**
 * @brief The accessors of a GLTF file.
 * @see GLTFDoc
 */
typedef struct {
    int bufferView;
    int byteOffset;
    int componentType;
    int count;
    char type[8];     
} GLTFAccessor;

/**
 * @brief The primitives of a GLTF file.
 * @see GLTFDoc
 */
typedef struct {
    int position;     
    int normal;       
    int tangent;
    int texcoord0;    
    int joints0;      
    int weights0;     
    int indices;      
    int material;     
} GLTFPrimitive;

/**
 * @brief The Mesh%es of a GLTF file.
 * @see Mesh
 * @see GLTFDoc
 */
typedef struct {
    GLTFPrimitive *prims;
    int primCount;
} GLTFMesh;

/**
 * @brief The individual interpolation of an Animation.
 * @see Animation
 * @see GLTFDoc
 */
typedef struct {
    int input;  
    int output;  
    int interpolation;
} GLTFAnimationSampler;

/**
 * @brief The channels of an Animation.
 * @see Animation
 * @see GLTFDoc
 */
typedef struct GLTFAnimationChannel{
    int sampler;      
    int target_node;  
    AnimationPath path;
} GLTFAnimationChannel;


/**
 * @brief The GLTF structure of an Animation.
 * @see Animation
 * @see GLTFDoc
 */
 
typedef struct {
    char name[64];
    int sampler_count;
    GLTFAnimationSampler *samplers;
    int channel_count;
    GLTFAnimationChannel *channels;
} GLTFAnimation;

/**
 * @brief The structure of an Skeletatal Animation loaded in from GLTFAnimation.
 * @see MeshNode
 * @see Globals
 * @see update_skin_matrices()
 * @see GLTFDoc
 */
typedef struct GLTFSkin {
    
    char name[256];                               /**<The name of the skin from load.*/
    bool free;                                    /**<If this skin is free.*/
    size_t id;                                    /**<The ID of this skin in Globals.skins.*/
    int joint_count;                              /**<The amount of joints.*/
    int * joints;                                 /**<The joints for skeletal animating.*/
    mat4 * final_mat;                             /**<The transformation after update_skin_matrices().*/
    mat4 * inverse_bind;                          /**<The inverse_bind that is computed on load_gltf().*/
    int ibm_accessor;                             /**<Which GLTFAccessor this refers to.*/
    int animation_indices[MAX_ANIMATION_INDICES]; /**<Animation indices into Asset.*/
    int animation_indices_count;                  /**<The amount of Animation indices.*/
    int ssbo_offset;                              /**<The offset into ::JOINT_SSBO.*/
    
} GLTFSkin;

/**
 * @brief The GLTFTexture before it is processed.
 * @see GLTFDoc
 */
typedef struct GLTFTexture
{
    
    int source;
    int sampler;

} GLTFTexture;

/**
 * @brief The Image before it is processed.
 * @see GLTFDoc
 */
typedef struct GLTFImage
{
    
    char uri[256];
    int buffer_view;
    char mime_type[256];
    char name[256];

} GLTFImage;

/**
 * @brief The sampler for the Image before it is processed.
 * @see GLTFDoc
 */
typedef struct GLTFSampler
{
    
    int mag_filter;
    int min_filter;
    int wrap_s;
    int wrap_t;
    char name[256];
    
    
} GLTFSampler;

struct MeshNode;
/**
 * @brief The entire GLTF after it is parsed via load_gltf().
 */
typedef struct {
    
    GLTFBuffer * buffers;   
    int bufferCount;
    GLTFBufferView * views;     
    int viewCount;
    GLTFAccessor * accessors; 
    int accessorCount;
    GLTFMesh * meshes;    
    int meshCount;
    GLTFMaterial * materials;    
    int material_count;
    struct MeshNode * nodes;
    int node_count;
    GLTFSkin * skins;
    int skin_count;
    GLTFAnimation * animations;
    int animation_count;
    GLTFTexture * textures;
    int texture_count;
    GLTFImage * images;
    int image_count;
    GLTFSampler * samplers;
    int sampler_count;
    
} GLTFDoc;

/**
 * @brief Loads a GLTF.
 * @param The path and file name of a GLTF.
 */
void load_gltf(const char * gltf_path);

#endif
