
/**
 * @file animation.h
 * @brief Skeletal animation and animation component playback and management.
 */
#ifndef ANIMATION_H
#define ANIMATION_H

#include "engine_types.h"

/**
 * @brief Tagged union for the value stored in a keyframe. 
 * @see core/animation.c
 * @see AnimationTrack
 * @see AnimationComponent
 */
typedef struct AnimationKeyframe
{
    float time;
    union
    {
        float v;
        vec3 v3;
        int i;
    } val;
    
} AnimationKeyframe;

/**
 * @brief Tagged union for the value stored in a keyframe. 
 * @see core/animation.c
 * @see AnimationComponent
 */
typedef struct AnimationTrack
{

    AnimationTargetType type; /**<The type of the data stored on AnimationKeyframe.*/
    AnimationKeyframe kf[MAX_KEYFRAMES]; /**<The AnimationKeyframe%s for this track.*/
    int kf_count; /**<The amount of AnimationKeyframe%s.*/
    float current_time; /**<How long the animation has been running.*/
    float duration; /**<The duration of all of the AnimationKeyframe%s.*/
    bool loop; /**<If the animation loops.*/

    AnimationDataType data_type; /**<The type of data that is changed during animation.*/
    size_t data_index_offset; /**<The index of the structure we are targeting.*/
    size_t data_byte_offset; /**<The byte offset in the structure we are targeting.*/
    void * data; /**<Stored pointer to data to change during animation.*/
    AnimationTargetType completion_type; /**<Type of data that is modified on completion.*/
    void * completion_data; /**<Pointer to the data that is modified on completion.*/
    bool active; /**<If this animation is currently running.*/
    
} AnimationTrack;

/**
 * @brief The animation component for interpolation between AnimationKeyframe%s. 
 * @see ::ANIMATION_COMPONENTS
 * @see core/animation.c
 * @see AnimationTrack
 * @see AnimationKeyframe
 * @see Entity
 */
typedef struct AnimationComponent
{

    AnimationTrack tracks[MAX_TRACKS]; /**<The AnimationTracks with individual values that occur simultaneously.*/
    int track_count;                   /**<The amount of AnimationTrack%s.*/
    bool free;                         /**<If the component is empty.*/
    Entity * ent;                      /**<The pointer to the Entity.*/
    
} AnimationComponent;

typedef struct GLTFAnimationChannel GLTFAnimationChannel;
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
typedef struct Animation {
    
    char name[256];
    int asset_id;
    int sampler_count;
    AnimationSampler * samplers;
    int channel_count;
    GLTFAnimationChannel * channels;
    
} Animation;

/**
 * @brief Samples a value for an animation sampler at a certain time value.
 * @param sample The animation sampler to sample.
 * @param t The time to sample at.
 * @param out_value Pointer to the float that recieves the value.
 * @pre out_value must not be NULL.
 */
void sample_animation(const AnimationSampler * sampler, float t, float *out_value);

/**
 * @brief Plays an animation at a certain time value.
 * @param anim The animation to play.
 * @param time The time to play the animation at.
 * @param entity_id The entity that plays the animation.
 */
void play_animation(Animation * anim, float time, int entity_id);

/**
 * @brief Finds the length of an animation.
 * @param anim The animation to use.
 */
float animation_length(Animation * anim);

/**
 * @brief Finds an animation via name.
 * @param name The name of the animation.
 * @param entity_id The entity to query.
 */
Animation * find_animation(const char * name, int entity_id);

/**
 * @brief Updates animation components (not skeletal) once a frame.
 * @param dt The time to play all components at.
 */
void update_animation_components(float dt);



#endif
