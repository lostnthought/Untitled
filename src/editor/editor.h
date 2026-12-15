/**
 * @file editor.h
 * @brief The debug editor UI for the engine.
 */

#ifndef EDITOR_H
#define EDITOR_H

#include "core/engine_types.h"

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

    NKSlider debug_third_person_camera_dir;
    NKSlider debug_third_person_camera_dist;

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
 * @brief Editor settings and engine global variables that can be changed through the editor. Also houses flags and indices for the editor UI.
 * @see editor/editor.c
 * @ingroup editor_group
 */
typedef struct EditorSettings
{

    /**
     * @name Debug View Selection
     * @brief Changes branches in main and postprocess shaders.
     * @see render/dynamic.frag
     * @see render/postprocess.frag
     * @{
     */
    DebugView current_debug_view; 
    PostprocessDView pp_dview;

    /**
     * @name Menu Toggles
     * @brief Toggles editor menus.
     * @see render_editor_menu()
     * @{
     */
    bool editor_menu_open;
    bool editor_mode;
    bool mesh_node_menu_open;
    bool material_menu_open;
    bool light_menu_open;
    bool main_menu_open;
    bool entity_menu_open;
    bool text_menu_open;
    bool audio_menu_open;
    bool selection_menu_open;
    bool lprobe_menu_open;
    bool ui_menu_open;
    bool asset_instance_menu_open;
    bool opening_menu;
    /** @} */

    SelectionMode SELMODE;

    bool element_drag_mode;
    bool text_box_drag_mode;

    /**
     * @name Rendering Toggles
     * @brief Toggles for individual rendering settings that change the rendering loop.
     * @see render_main_menu()
     * @{
     */
    bool SSAO;
    bool SSR;
    bool DOF;
    bool MBLUR;
    bool TAA;
    bool BLOOM;
    bool MSAA;
    bool VSYNC;
    bool NOISE;
    bool LUT;
    bool ACES;
    bool UI;
    bool FULL_GBUFFER;
    /** @} */

    /**
     * @name Depth of field options
     * @brief Changes the parameters for DOF.
     * @see render_main_menu()
     * @see render/coc.frag
     * @see render/postprocess.frag
     * @{
     */
    bool dof_expanded;
    float DOF_fstop;
    float DOF_focal_length;
    float DOF_sensor_height;
    float DOF_max_blur_radius;
    /** @} */

    bool wireframe_toggled; /**<Shows wireframes around many structures: Light%s, ReflectionProbe%s, AudioProbe%s, AudioPortal%s, AABB%s, etc.*/

    /**
     * @brief Tracks rendering dimensions in editor menu.
     * @see render_main_menu()
     * @{
     */
    int res_width;
    int res_height;
    /** @} */

    bool debug_third_person_camera;
    vec3 third_person_camera_dir;
    float third_person_camera_dist;
    
    /**
     * @name Selected IDs
     * @brief Tracks selected ids for many engine structures.
     * @see core/input.c
     * @{
     */
    int selected_material_mn_id;
    int selected_sm_id;
    int selected_gltf_file_id;
    int selected_rprobe_file_id;
    int selected_asset_id;
    int selected_light_id;
    int selected_mn_id;
    int selected_ent_id;
    int selected_text_id;
    int selected_audio_emitter_id;
    int selected_audio_portal_id;
    int selected_audio_probe_volume_id;
    int selected_lighting_probe_volume_id;
    int selected_fullscreen_option;
    int current_fullscreen_option;
    int selected_ui_element_id;
    int selected_ui_menu_id;
    int selected_ui_action_id;
    int selected_ui_hover_id;
    int selected_asset_instance_id;
    int selected_asset_instance_mn_id;
    int selected_r_probe;
    /** @} */

    vec3 rotation_axis; /**<The rotation axis for rotation operations in the editor.*/
    float rotation_angle; /**<The current angle for rotation operations in the editor.*/
    
    /**
     * @name PV Overlay
     * @brief Toggles debug overlays for the OBB%s for ProbeVolume%s.
     * @{
     */
    bool audio_probe_volume_overlay;
    bool lighting_probe_volume_overlay;
    /** @} */

    /**
     * @name Light menu options
     * @brief Handles various lighting and lightmap options.
     * @see render_light_menu()
     * @see light/lightmap.c
     * @{
     */
    int lm_iterations; /**<The amount of iterations to bake a lightmap.*/
    int probe_iterations; /**<The amount of iterations to bake each probe.*/
    float texels_per_uv_unit; /**<Controls the texel density of the uv lightmapper.*/
    float ao_threshold; /**<Controls the distance threshold for AO detection.*/
    int ao_iterations; /**<Controls how many iterations per lightmap iteration perform the AO check.*/
    bool mfactor_enabled; /**<Controls how many iterations per lightmap iteration perform the AO check.*/
    float mfactor; /**<Controls how many iterations per lightmap iteration perform the AO check.*/
    /** @} */

    int audio_probe_iterations; /**<The amount of iterations (sample rays) to bake per AudioProbe.*/
    int audio_probe_bounces; /**<The amount of bounces to accept per AudioProbe iteration.*/

    float render_framerate_target; /**<The target framerate for rendering and processing ui events (a cap).*/

    float reverb_wet; /**<Controls the volume of the reverb signal.*/
    float volume; /**<Controls the engine volume.*/
        
    /**
     * @name OBB Axis
     * @brief Handles OBB rotation (mainly for LPV%s and APV%s).
     * @{
     */
    float obb_axis_x_angle;
    float obb_axis_y_angle;
    float obb_axis_z_angle;
    /** @} */

    AABB lm_aabb; /**<The AABB that sizes the current lightmap in world space.*/

    size_t undo_stack_max_byte_size; /**<The maximum memory value for the Undo stack.*/
    
} EditorSettings;

/**
 * @brief The structure used for **some** dropdown abstractions in the Editor UI. 
 * @see editor/editor.c
 * @ingroup editor_group
 */
typedef struct ComboLabel {

    char buffer[MAX_TEX_LABELS][LABEL_LEN];
    const char *ptrs[MAX_TEX_LABELS];
    int selected;
  
    int item_to_id[MAX_TEX_LABELS];
    int item_count;

} ComboLabel;


/**
 * @brief Initializes Undo%s inside of ::UNDOS to free state.
 */
void UNDO_INIT();

/**
 * @brief Renders the editor menus.
 */
void render_editor_menu();

/**
 * @brief Initializes each FileDirectoryRegistry based on initial paths.
 */
void FILE_DIR_REGISTRY_INIT();

/**
 * @brief Toggles the performance overlay menu: ::PERFORMANCE_OVERLAY_MENU.
 */
void toggle_performance_overlay();

/**
 * @brief Fills performance overlay with text based on current GPU profiling information.
 * @param query_s The result of glQueries for the current frame.
 */
void update_performance_overlay(GLuint64 query_s[PQUERY_MAX]);

/**
 * @brief Allocates and initializes position of the TextBox%es for the performance overlay.
 */
void create_performance_overlay();

/**
 * @brief Performs an Undo (switch-case into each UndoStructureType).
 * @param The Undo to perform.
 */
void execute_undo(Undo * undo);


/**
 * @brief Performs top-most Undo and moves the top-most pointer to the previous.
 */
void perform_newest_undo();

/**
 * @brief Performs top-most Redo (Undo->next) and moves pointers upward.
 */
void perform_newest_redo();

#endif
