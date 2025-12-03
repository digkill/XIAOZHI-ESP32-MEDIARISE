
void Application::StartMediarise() {
    auto& board = Board::GetInstance();
    auto display = board.GetDisplay();
    
    // Initialize Audio Service
    auto codec = board.GetAudioCodec();
    audio_service_.Initialize(codec);
    audio_service_.Start();

    // Draw Yellow Eyes
    {
        DisplayLockGuard lock(display);
        lv_obj_t * scr = lv_scr_act();
        lv_obj_clean(scr);
        lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
        
        // Left eye
        lv_obj_t * left_eye = lv_obj_create(scr);
        lv_obj_set_size(left_eye, 60, 60);
        lv_obj_set_style_radius(left_eye, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(left_eye, lv_color_hex(0xFFFF00), 0); // Yellow
        lv_obj_set_style_border_width(left_eye, 0, 0);
        lv_obj_align(left_eye, LV_ALIGN_CENTER, -50, 0);
        
        // Right eye
        lv_obj_t * right_eye = lv_obj_create(scr);
        lv_obj_set_size(right_eye, 60, 60);
        lv_obj_set_style_radius(right_eye, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(right_eye, lv_color_hex(0xFFFF00), 0); // Yellow
        lv_obj_set_style_border_width(right_eye, 0, 0);
        lv_obj_align(right_eye, LV_ALIGN_CENTER, 50, 0);
    }

    // Play startup sound
    audio_service_.PlayWav("/sdcard/music.wav");
}
