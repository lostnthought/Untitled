/**
 * @file audio_ir.h
 * @brief Audio IR processing, hrtf loading and parsing, and audio threading.
 * @see init.c for the audio thread convolution.
 */

#ifndef AUDIO_IR_H
#define AUDIO_IR_H

#include "core/engine_types.h"

/**
 * @brief Weights used for interpolating between audio probes.
 * @see interpolate_nearest_aprobes()
 * @ingroup aprobe_group
 */
typedef struct AudioProbeWeights
{

    int count; /**<The amount of probes that were sampled.*/
    int APV_id; /**<Which APV these probes belong to.*/ 
    int probes[MAX_INTERP_APROBES]; /**<The indices of the AudioProbe%s.*/
    float weights[MAX_INTERP_APROBES]; /**<The weights that correspond to each probe's value.*/
    
} AudioProbeWeights;

/**
 * @brief The data for the thread that prepares IRs by rotating then convolving them with an HRTF before it presents it to the audio thread.
 * @see audio_ir.c
 * @ingroup aprobe_group
 */
typedef struct HRTFThreadData
{

    SDL_Thread * t; /**<The thread object.*/
    SDL_mutex * mutex; /**<The mutex used when signalling a job.*/
    SDL_cond * work_cond; /**<The job signal.*/

    SDL_SpinLock ir_swap_lock; /**<The spinlock used when presenting an IR to the audio thread.*/

    vec3 last_pos; /**<The last job's position.*/
    vec3 last_fwd; /**<The last job's direction.*/

    bool stop_requested; /**<Used to quit gracefully.*/
    bool new_probe_ready; /**<If a new job is ready.*/

    AudioProbeWeights w; /**<Current job's weights.*/

    PartitionTable tables[PARTITION_BUFFERS]; /**<The partitions for overlap-add quad-buffered. Writes into the empty one.*/

    PartitionTable * FRONT; /**<The current partition presented to the audio thread.*/
    
} HRTFThreadData;

/**
 * @brief Scratch buffers and dimensions used for audio convolution FFTs.
 * @see init_audio_scratch_buffers()
 * @see allocate_audio_scratch_hrtf()
 * @ingroup aprobe_group
 */
typedef struct AudioScratchBuffers
{

    SDL_mutex * aprobe_mutex; /**<Used when loading new APV%s to avoid concurrency with the HRTF thread.*/

    int block_size; /**<Currently 512.*/
    int padded_len; /**<Currently 1024.*/
    int complex_len; /**<(padded_len / 2) + 1*/
    int final_ir_len; /**<MAX_SAMPLES + hrtf_length - 1*/
    int ir_len; /**<MAX_IR_SAMPLES + hrtf_length - 1 and rounded up to next power of 2.*/
    int complex_ir_len; /**<(padded_len / 2) + 1*/

    float * HRTF_IR_IN; /**<Buffer used when splitting IR into partitions.*/
    fftwf_plan fwd_plan; /**<The plan used when splitting IR into partitions.*/
    fftwf_plan static_fwd_plan; /**<Unusued - was used when parsing in sofas.*/
    fftwf_plan IR_fwd_plan; /**<Forward plan used when convolving IR with HRTF.*/
    fftwf_plan IR_bwd_plan; /**<Inverse plan used when convolving IR with HRTF.*/
    fftwf_plan bwd_plan; /**<Unusued - was used when parsing in sofas.*/

    float * IR_SUM_L; /**<Used to hold the output of the inverse FFT of the IR with the HRTF.*/
    float * IR_SUM_R; /**<Used to hold the output of the inverse FFT of the IR with the HRTF.*/
    fftwf_complex * IR_SUM_L_FWD; /**<Used to accumulate the complex multiply of IR with the HRTF.*/
    fftwf_complex * IR_SUM_R_FWD; /**<Used to accumulate the complex multiply of IR with the HRTF.*/
    float * STATIC_HRTF_L[SH_MAX]; /**<The static HRTF loaded from HRTF.bin.*/
    float * STATIC_HRTF_R[SH_MAX]; /**<The static HRTF loaded from HRTF.bin.*/
    fftwf_complex * STATIC_HRTF_L_FWD[SH_MAX]; /**<The forward FFT of the static HRTF loaded from HRTF.bin.*/ 
    fftwf_complex * STATIC_HRTF_R_FWD[SH_MAX]; /**<The forward FFT of the static HRTF loaded from HRTF.bin.*/ 
    float * IR_ROT[SH_MAX]; /**<The IR with rotated SH.*/
    fftwf_complex * IR_ROT_FWD[SH_MAX]; /**<The forward FFT of the rotated IR.*/

} AudioScratchBuffers;

/**
 * @brief The IR ::CONVOLVER_NODE used to process frames in the audio thread.
 * @see init_audio_scratch_buffers()
 * @see convolver_node_process_pcm_frames()
 * @ingroup aprobe_group
 */
typedef struct ConvolverNode
{

    ma_node_base base; /**<miniaudio node base.*/
    ma_mutex lock; /**<Unused mutex for the audio thread.*/
    int block_size; /**<Currently 512.*/
    int padded_len; /**<Currently 1024.*/
    int complex_len; /**<(padded_len / 2) + 1*/
    int tail_len; /**<Currently: = block_size*/
    PartitionTable * ir; /**<The pointer to the new IR to convolve with.*/
    PartitionTable * prev_ir; /**<The pointer to the previous IR we were convolving with.*/

    fftwf_plan fwd_plan; /**<Forward plan used when convolving IR with current audio stream.*/
    fftwf_plan bwd_plan; /**<Inverse plan used when convolving IR with current audio stream.*/

    fftwf_complex * MONO_FWD; /**<Contains the output of the forward FFT of IR with current audio stream.*/
    fftwf_complex * AUDIO_HISTORY[NUM_PARTITIONS_MAX]; /**<Contains the history of MONO_FWD up to NUM_PARTITIONS_MAX.*/
    
    fftwf_complex * PREV_SUM_L; /**<The complex multiply of the previous IR with the partitions.*/
    fftwf_complex * PREV_SUM_R; /**<The complex multiply of the previous IR with the partitions.*/
    fftwf_complex * SUM_L; /**<The complex multiply of the new IR with the partitions.*/
    fftwf_complex * SUM_R; /**<The complex multiply of the new IR with the partitions.*/

    int history_head; /**<Contains the current position in the audio history buffer.*/
    
    float * PREV_LEFT_OUT; /**<Contains the output of the inverse FFT of the previous IR with current audio stream.*/
    float * PREV_RIGHT_OUT; /**<Contains the output of the inverse FFT of the previous IR with current audio stream.*/
    float * LEFT_OUT; /**<Contains the output of the inverse FFT of the new IR with current audio stream.*/
    float * RIGHT_OUT; /**<Contains the output of the inverse FFT of the new IR with current audio stream.*/

    float * PREV_TAIL_LEFT; /**<Contains the tail of the previous IR.*/
    float * PREV_TAIL_RIGHT; /**<Contains the tail of the previous IR.*/
    float * TAIL_LEFT; /**<Contains the tail of the new IR.*/
    float * TAIL_RIGHT; /**<Contains the tail of the new IR.*/

    int crossfade_pos; /**<The amount of samples crossfaded so far.*/
    bool crossfading; /**<Indicates if it is still crossfading between an old and new IR.*/
    
    
} ConvolverNode;


/**
 * @brief Biquad filter. Used for audio probe baking.
 * @see process_biquad()
 */
typedef struct {
    float b0, b1, b2, a0, a1, a2;
    float x1, x2, y1, y2;
} Biquad;

/**
 * @brief Baked IR samples loaded in from binary into APV%s from ProbeVolume%s.
 * @see bake_audio_probe_volume()
 * @ingroup aprobe_group
 */
typedef struct AudioProbe
{

    size_t ir_length; /**<The amount of IR samples for this probe.*/
    vec3 pos; /**<The world position of this probe.*/
    float rt60[AUDIO_NUM_BANDS]; /**<The RT60 from schroeder integration.*/
    float slope[AUDIO_NUM_BANDS]; /**<The slope from EDC.*/
    float (* final_ir)[SH_MAX]; /**<The baked IR samples by 9 SH.*/
    
} AudioProbe;

/**
 * @brief Rotates the SH.
 * @param OUT The array of rotated SH.
 * @param SH The input SH.
 * @param rot The rotation matrix.
 * @author John Hable.
 * @ingroup aprobe_group
 */
void rotate_sh(float * OUT, float SH[SH_MAX], mat3 rot);

/**
 * @brief FFTs the newest audio chunk with the partitioned overlap-add buffer.
 * @param node The convolver node that is processing the audio.
 * @param crossfading If we are currently crossfading into a new IR this frame.
 * @ingroup aprobe_group
 */
void fft_channels(ConvolverNode * node, bool crossfading);

/**
 * @brief Evaluates 9 spherical harmonics based on direction.
 * @param dir The direction to evaluate.
 * @param SH The output SH array.
 * @ingroup aprobe_group
 */
void evaluate_sh(vec3 dir, float SH[SH_MAX]);

/**
 * @brief Loads a stored HRTF from engine binary.
 * @param filename The file to load.
 * @ingroup aprobe_group
 */
void load_hrtf_from_binary(const char * filename);


/**
 * @brief Initializes the worker thread that convolves the audio probes with the HRTF.
 * @param td The worker thread data.
 * @ingroup aprobe_group
 */
void init_hrtf_worker_thread(HRTFThreadData * td);

/**
 * @brief Cleans up the worker thread that convolves the audio probes with the HRTF.
 * @param td The worker thread data.
 * @ingroup aprobe_group
 */
void delete_hrtf_worker_thread(HRTFThreadData * td);


#endif
