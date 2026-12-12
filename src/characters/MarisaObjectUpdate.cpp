// TH123 JP 1.10a Marisa object update at 0x004D5200.
// The 59,624 callable / 60,756 owned bytes still differ at one tail jump.
#include "characters/MarisaObjectUpdate.hpp"
namespace th123 {
static __forceinline void grow_scale(MarisaObjectUpdateView &obj)
{
    float *params = obj.params_340;
    float next = params[1] + obj.scale_x_11c;
    obj.scale_x_11c = next;
    obj.scale_y_120 = next;
    next = static_cast<float>(params[1] * static_cast<double>(0.92f));
    params[1] = next;
    if (next < static_cast<double>(0.05f)) params[1] = 0.05f;
}

#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))
#define WAVE(n) owner_348->dispatch_character_wave_handle(n)
#define SPAWN_OWNED(a,x,y,d,l,p,n) owner_348->spawn_owned(a,x,y,d,l,p,n)
#define RETIRE() do { retire(); return; } while(0)
#define MOVE() do { x_ec = facing_104 * velocity_x_f4 + x_ec; y_f0 = velocity_y_f8 + y_f0; } while(0)
#define FINISH() do { if (advance_frame()) retire(); return; } while(0)
static __forceinline bool fade_scaled_801(MarisaObjectUpdateView *object)
{
    object->scale_x_11c *= 0.85f;
    object->scale_y_120 *= 0.85f;
    if (object->color_a_113 < 10) return true;
    object->color_a_113 -= 10;
    if (object->color_g_111 >= 20) {
        object->color_g_111 -= 20;
        object->color_r_112 -= 20;
    }
    return false;
}
void MarisaObjectUpdateView::update_action_state() {
    // Shared parameter packets, identified by the target stack slots.
    float packet_10[4];
    float packet_20[4];
    float packet_30[4];
    float packet_40[4];
    float packet_50[4];
    float packet_60[4];
    float packet_70[4];
    float packet_80[4];
    float packet_8c[3];
    float packet_98[3];
    float packet_a4[3];
    float packet_b0[3];
    float packet_bc[3];
    float packet_c8[3];
    float packet_d4[3];
    float packet_e0[3];
    float packet_ec[3];
    float packet_f8[3];
    float packet_104[3];
    float packet_110[3];
    float packet_11c[3];
    float packet_128[3];
    float packet_134[3];
    float packet_140[3];
    float packet_14c[3];
    float packet_158[3];
    float packet_164[3];
    float packet_170[3];
    float packet_17c[3];
    float packet_188[3];
    float packet_194[3];
    float packet_1a0[3];
    float packet_1ac[3];
    float packet_1b8[3];
    float packet_1c4[3];
    float packet_1d0[3];
    float packet_1dc[3];
    float packet_1e8[3];
    float packet_1f4[3];
    float packet_200[3];
    float packet_20c[3];
    float packet_218[3];
    float packet_224[3];
    float packet_230[3];
    float packet_23c[3];
    float packet_248[3];
    float packet_254[3];
    float packet_260[3];
    float packet_26c[3];
    float packet_274[2];
    float packet_280[3];
    float packet_28c[3];
    float packet_298[3];
    float packet_2a4[3];
    float packet_2b0[3];
    float packet_2bc[3];
    float packet_2c8[3];
    float packet_2d4[3];
    float packet_2e0[3];
    float packet_2ec[3];
    float packet_2f8[3];
    float packet_304[3];
    float packet_310[3];
    float packet_31c[3];
    float packet_328[3];
    float packet_32c[1];
    int count;
switch(action_id_13c) {
// The primary effect, dispatched by sequence.
case 800: {

    if (state_180 == 5) RETIRE();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
        byte_184 = 1;
        word_364 = 0;
    }
    ++word_364;
    motion_004.set_components(params_340[0], static_cast<float>(params_340[1] + word_364 * 0.2f));
    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0)
        RETIRE();
    switch (sequence_index_13e) {
    case 0: case 1: {
        if (emit_repeated(0,0,4)) RETIRE();
        rotation_12c = params_340[0];
        turn_heading(0.0f, params_340[3], 100.0f);
        bool burst = frame_timer_142 > 180 || state_180;
        if (!burst) {
            double y_before_height = y_f0;
            burst = stage_surface_height() >= y_before_height;
        }
        if (burst) {
            WAVE(41);
            retire();
            packet_260[0] = 0.0f; packet_260[1] = 0.0f; packet_260[2] = 0.0f;
            for (int count = 0; count < 6; ++count) {
                packet_260[0] = RF(360);
                packet_260[2] = 7.0f;
                spawn_unparented(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_260,3);
            }
            packet_260[2] = 8.0f;
            spawn_unparented(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_260,3);
        }
        break;
    }
    case 2: case 3: case 4: case 5:
        if (emit_repeated(0,0,3)) RETIRE();
        rotation_12c += 30.0;
        if (time_counter_144 == 10) {
            packet_254[0] = 0.0f; packet_254[1] = 0.0f; packet_254[2] = 8.0f;
            SPAWN_OWNED(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_254,3);
            for (int count = 0; count < 4; ++count) {
                packet_254[0] = RF(360);
                packet_254[2] = 7.0f;
                spawn_unparented(800,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_254,3);
            }
            RETIRE();
        }
        break;
    case 6: {
        if (time_counter_144 > 20) {
            scale_x_11c *= 0.85f;
            scale_y_120 *= 0.85f;
            if (color_a_113 < 10) RETIRE();
            if (time_counter_144 > 10) color_a_113 -= 10;
        } else {
            const double scale_x = (time_counter_144%2)*0.1f+2.0;
            scale_x_11c = static_cast<float>(scale_x);
            scale_y_120 = static_cast<float>(0.1f*(time_counter_144%2)+2.0);
        }
        break;
    }
    case 7:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1] -= 0.4f;
        if (params_340[1] < 0.5) params_340[1] = 0.5f;
        x_ec = facing_104*velocity_x_f4+x_ec;
        y_f0 = velocity_y_f8+y_f0;
        scale_x_11c *= 0.97f;
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 5) RETIRE();
        color_a_113 -= 5;
        color_r_112 -= 5;
        color_g_111 -= 5;
        break;
    case 8:
        scale_x_11c += 0.3f;
        scale_y_120 += 0.3f;
        if (color_a_113 < 20) RETIRE();
        color_a_113 -= 20;
        color_r_112 -= 20;
        color_g_111 -= 20;
        break;
    }
    MOVE();
    FINISH();


}
case 801: {

    switch (sequence_index_13e) {
    case 0: {
        if (state_180==5 || emit_repeated(0,3,5)) RETIRE();
        params_340[1] += 0.5;
        turn_heading(0.0f, 0.25f, 100.0f);
        motion_004.set_components(params_340[0],params_340[1]);
        rotation_12c += 10.0;
        const double pulse = lookup_orientation_sine_quantized_abs(static_cast<float>(10*time_counter_144))*0.5;
        float scale = static_cast<float>(pulse+1.0);
        scale_x_11c=scale; scale_y_120=scale;
        if (time_counter_144%7==0) {
            packet_1b8[0] = params_340[0]; packet_1b8[1] = 0.0f; packet_1b8[2] = 2.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_1b8,3);
        }
        if (x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        advance_six(0);
        bool burst = time_counter_144>180 || state_180;
        if (!burst) {
            double y_before_height=y_f0;
            burst=stage_surface_height()>=y_before_height;
        }
        if (burst) {
            WAVE(3);
            retire();
            packet_280[0] = 0.0f; packet_280[1] = 0.0f; packet_280[2] = 3.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_280,3);
            for (int count = 0; count < 12; ++count) {
                packet_280[0]=RF(360);
                packet_280[1]=static_cast<float>(RF(10)+5.0);
                packet_280[2]=5.0f;
                spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_280,3);
            }
            packet_280[2]=6.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_280,3);
        }
        MOVE();
        break;
    }
    case 1: {
        if (state_180==5 || emit_repeated(0,3,5)) RETIRE();
        params_340[1] += 0.5;
        turn_heading(0.0f, 0.25f, 100.0f);
        motion_004.set_components(params_340[0],params_340[1]);
        rotation_12c += 10.0;
        float scale = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(10*time_counter_144))*0.5+1.0);
        scale_x_11c=scale; scale_y_120=scale;
        if (time_counter_144%4==0) {
            packet_200[0] = params_340[0]; packet_200[1] = 0.0f; packet_200[2] = 2.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_200,3);
        }
        if (x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        advance_six(0);
        bool burst = time_counter_144>180 || state_180;
        if (!burst) {
            double y_before_height=y_f0;
            burst=stage_surface_height()>=y_before_height;
        }
        if (burst) {
            WAVE(3);
            retire();
            packet_298[0] = 0.0f; packet_298[1] = 0.0f; packet_298[2] = 4.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_298,3);
            for (int count = 0; count < 12; ++count) {
                packet_298[0]=RF(360);
                packet_298[1]=static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+5));
                packet_298[2]=5.0f;
                spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_298,3);
            }
            packet_298[2]=7.0f;
            spawn_unparented(801,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_298,3);
        }
        MOVE();
        break;
    }
    case 2:
        scale_x_11c+=0.1f; scale_y_120+=0.1f;
        if (color_a_113<=20) RETIRE();
        color_a_113-=20; color_r_112-=20; color_b_110-=20;
        break;
    case 3:
        if (frame_index_140==1) {
            if (fade_scaled_801(this)) RETIRE();
            break;
        }

            advance_six(0);
            if (state_180) {
                if (state_180 == 4) byte_184=0;
                if (++word_368>5) { word_368=0; state_180=0; }
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            if (!byte_184) { next_sequence_frame(); return; }
        break;
    case 4:
        if (frame_index_140!=1) {

            advance_six(0);
            if (state_180) {
                if (state_180 == 4) byte_184=0;
                if (++word_368>10) { word_368=0; state_180=0; }
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            if (!byte_184) { frame_timer_142=0; frame_index_140=1; }
            break;
        }

            if (fade_scaled_801(this)) RETIRE();
        break;
    case 5:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.4f;
        if (params_340[1]<0.5) params_340[1]=0.5f;
        MOVE();
        scale_x_11c*=0.97f; scale_y_120=scale_x_11c;
        if (color_a_113<5) RETIRE();
        color_a_113-=5; color_r_112-=5; color_g_111-=5;
        break;
    case 6: case 7:
        scale_x_11c+=0.3f; scale_y_120+=0.3f;
        if (color_a_113<20) RETIRE();
        color_a_113-=20;
        break;
    }
    FINISH();

// Primary802:4BCD47, five nested phases; owner348 is receiver of465190/45C030.

}
case 802: {

    if (state_180==5) RETIRE();
    switch (sequence_index_13e) {
    case 0: {
        if (emit_repeated(0,4,5)) RETIRE();
        rotation_12c+=12.0;
        velocity_y_f8-=0.85f;
        if (x_ec>1380.0f || x_ec<-100.0) RETIRE();
        int burst=state_180;
        if (!burst) {
            double y_before_height=y_f0;
            burst=stage_surface_height()>=y_before_height;
        }
        if (burst) {
            retire();
            packet_2b0[0] = 0.0f; packet_2b0[1] = 0.0f; packet_2b0[2] = 1.0f;
            WAVE(3);
            SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2b0,3);
            for (count = 0; count < 8; ++count) {
                packet_2b0[0]=static_cast<float>(mt19937_next_u32()%360u);
                packet_2b0[2]=2.0f;
                SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2b0,3);
            }
            for (count = 0; count < 8; ++count) {
                packet_2b0[0]=static_cast<float>(mt19937_next_u32()%360u);
                packet_2b0[2]=3.0f;
                SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2b0,3);
            }
            packet_2b0[2]=4.0f;
            SPAWN_OWNED(802,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2b0,3);
            return;
        }
        break;
    }
    case 1:
        if(frame_index_140>0) {
            scale_x_11c*=0.85f;scale_y_120*=0.85f;
            if(color_a_113<10) RETIRE();
            if(time_counter_144>10) color_a_113-=10;
        } else {
            if(state_180==6) {state_180=0;++byte_184;}
            if(state_180) {
                if(++word_368>5) {word_368=0;state_180=0;}
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(0.1f*(time_counter_144%2)+1.0);
            if(!byte_184) {frame_timer_142=0;frame_index_140=1;}
        }
        break;
    case 2:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.75;
        if(params_340[1]<0.25) params_340[1]=0.25f;
        field_370*=0.995f;
        rotation_12c=field_370+rotation_12c;
        scale_x_11c*=1.005f;scale_y_120=scale_x_11c;
        if(color_a_113<5) RETIRE();
        color_a_113-=5;
        if(color_r_112>=10) {color_r_112-=10;color_g_111-=10;}
        break;
    case 3:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.25;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        field_370*=0.995f;
        rotation_12c=field_370+rotation_12c;
        scale_x_11c*=0.97f;scale_y_120=scale_x_11c;
        if(color_a_113<5) RETIRE();
        color_a_113-=5;
        if(color_r_112>=10) {color_r_112-=10;color_g_111-=10;}
        break;
    case 4:
        scale_x_11c+=0.5;scale_y_120+=0.5;
        if(color_a_113<25) RETIRE();
        color_a_113-=25;
        break;
    }
    MOVE();FINISH();

}
case 803: {

    if(sequence_index_13e==0 || sequence_index_13e==1) {
        if(word_364%3==0) state_180=0;

        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 40; ++count)
                emit_effect(201,static_cast<float>(RF(15)+(static_cast<double>(30*count*facing_104)+x_ec)),y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        if(owner_348->action_id_13c==411 && owner_348->sequence_index_13e<5) {
            x_ec=static_cast<float>(44*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+85.0);
        } else if(owner_348->action_id_13c==415 && owner_348->sequence_index_13e<5) {
            x_ec=static_cast<float>(48*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+104.0);
        } else select_sequence(2);
        ++word_364;
    }
    if(sequence_index_13e==2) {
        byte_184=0;
        scale_y_120*=0.8f;
        scale_x_11c+=0.1f;
        if(time_counter_144==40) RETIRE();
    }
    switch(sequence_index_13e) {
    case 3:
        rotation_12c = RF(360);
        if(emit_repeated(0,0,0)) RETIRE();
        if(related_34c) {
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if(related_34c->word_364 != 0) {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
                if(scale_x_11c < 0.01f) RETIRE();
            }
        } else {
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
            if(scale_x_11c < 0.01f) RETIRE();
        }
        break;
    case 4:
        field_370 -= 20.0f;
        field_374 += field_378;
        if(word_364 == 0) {
            field_378 += 3.0f;
            publish_bounds(0, static_cast<int>(scale_y_120 * 35.0), static_cast<int>(field_374), static_cast<int>(scale_y_120 * -35.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
            advance_six(0);
            if(state_180 != 0 && ++word_366 >= 3) {
                state_180 = 0;
                word_366 = 0;
            }
            if(advance_phase(2)) {
                byte_184 = 0;
                word_364 = 1;
                return;
            }
            if(byte_184 <= 0) {
                word_364 = 1;
                return;
            }
            if(owner_348->action_id_13c == 411 && owner_348->sequence_index_13e < 5) {
                x_ec = static_cast<float>(44 * facing_104 + owner_348->x_ec);
                y_f0 = static_cast<float>(owner_348->y_f0 + 85.0);
            } else if(owner_348->action_id_13c == 415 && owner_348->sequence_index_13e < 5) {
                x_ec = static_cast<float>(48 * facing_104 + owner_348->x_ec);
                y_f0 = static_cast<float>(owner_348->y_f0 + 104.0);
            } else {
                word_364 = 1;
                return;
            }
            if(owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                for(count = 0; count < 40; ++count) {
                    emit_effect(201, static_cast<float>(RF(15) + (static_cast<double>(30 * count * facing_104) + x_ec)), y_f0, static_cast<unsigned char>(facing_104), 1);
                    if(scale_x_11c * 256.0 > 30 * count) count = 40;
                }
                RETIRE();
            }
        } else {
            field_378 *= 0.8f;
            byte_184 = 0;
            scale_y_120 *= 0.85f;
            if(scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    case 5: {
        rotation_12c = RF(360);
        if(!related_34c) RETIRE();
        float dist = related_34c->field_374;
        x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-related_34c->rotation_12c) * dist * related_34c->facing_104 + related_34c->x_ec);
        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->rotation_12c) * dist + related_34c->y_f0);
        if(related_34c->word_364 != 0) {
            scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.8f));
            if(scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    }
    }
    if(advance_frame()) retire();
    if(sequence_index_13e == 4) set_crop_rect(field_370, 0.0f, field_374, 256.0f);
    return;

}
case 804: {

    if(sequence_index_13e==0) {
        motion_004.set_components(params_340[0],params_340[1]);
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0+=velocity_y_f8;
        float scale=static_cast<float>(RF(60)*static_cast<double>(0.01f)+0.7f);
        scale_x_11c=scale;scale_y_120=scale;
        if(state_180==6) {state_180=0;++byte_184;}
        int land=state_180;
        if(!land) {
            double y_before_height=static_cast<double>(velocity_y_f8)+y_f0;
            land=stage_surface_height()>=y_before_height;
        }
        if(land) {
            next_sequence_block();
            scale_x_11c=2.0f;scale_y_120=2.0f;
            return;
        }
    }
    if(sequence_index_13e==1) {
        ++word_364;
        scale_x_11c*=0.85f;scale_y_120=scale_x_11c;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
    }
    if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
    FINISH();


}
case 810: {

    motion_004.set_components(params_340[0],params_340[1]);
    params_340[1]-=0.5;
    if(params_340[1]<0.0) params_340[1]=0.0f;
    rotation_12c+=8.0;
    if(color_a_113<=10) RETIRE();
    color_a_113-=10;
    if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
    MOVE();FINISH();

}
case 811: {

    switch(sequence_index_13e) {
    case 0:
        if(state_180==5 || emit_repeated(1,3,7)) RETIRE();
        advance_six(0);
        if(owner_348->byte_608 >= 4) advance_phase(1);
        if(time_counter_144>0 && time_counter_144%5==0 && time_counter_144<=10) {
            for (count = 0; count < 6; ++count) {

                packet_224[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet_224[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet_224[2]=5.0f;
                if(packet_224[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(811,static_cast<float>(20*time_counter_144*facing_104+x_ec),y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet_224,3);
            }
        }
        if(time_counter_144<=120 && byte_184>0) {MOVE();}
        else {next_sequence_block();return;}
        break;
    case 1:
        params_340[1]*=0.9f;
        motion_004.set_components(params_340[0],params_340[1]);
        MOVE();
        break;
    case 2:
        scale_x_11c+=field_370;scale_y_120=scale_x_11c;
        field_370-=0.2f;
        if(field_370<=static_cast<double>(0.1f)) field_370=0.1f;
        if(time_counter_144>10) {
            if(color_a_113<=8) RETIRE();
            color_a_113-=8;color_r_112-=8;color_g_111-=8;
        }
        break;
    case 3:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.0) params_340[1]=0.0f;
        scale_x_11c*=0.95f;scale_y_120=scale_x_11c;
        if(static_cast<double>(time_counter_144)>params_340[3]) {
            if(color_a_113<=15) RETIRE();
            color_a_113-=15;color_r_112-=15;color_g_111-=15;
        }
        MOVE();
        break;
    case 4:
        scale_x_11c+=field_370;scale_y_120=scale_x_11c;
        field_370-=0.2f;
        if(field_370<=static_cast<double>(0.1f)) field_370=0.1f;
        if(color_a_113<=20) RETIRE();
        color_a_113-=20;color_r_112-=20;color_g_111-=20;
        break;
    case 5:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(velocity_y_f8*0.25+y_f0);
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
        if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        break;
    }
    if(advance_frame()) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
    return;

}
case 812: {

    switch(sequence_index_13e) {
    case 0: case 2: {
        short owner_action=owner_348->action_id_13c;
        if(owner_action!=510 && owner_action!=511 && owner_action!=512 && owner_action!=513) RETIRE();
        double cosine=lookup_orientation_cosine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0));
        x_ec=static_cast<float>(cosine*static_cast<float>(58*facing_104)+owner_348->x_ec);
        double y_offset=lookup_orientation_sine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0))*58.0;
        y_f0=static_cast<float>(y_offset+(owner_348->y_f0+100.0));
        rotation_12c=owner_348->rotation_12c;
        if(time_counter_144%8==0) {

            packet_110[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%20u)+static_cast<double>(rotation_12c)-10.0);
            float speed=static_cast<float>(RF(150)*static_cast<double>(0.1f));
            packet_110[1]=static_cast<float>(speed+20.0);
            packet_110[2]=3.0f;
            spawn_unparented(812,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_110,3);
        }
        advance_six(0);
        if(state_180) {
            owner_348->state_180=state_180;
            if(++word_364>=10) {state_180=0;word_364=0;}
        }
        if(owner_348->sequence_index_13e!=1) RETIRE();
        break;
    }
    case 1: {
        short owner_action=owner_348->action_id_13c;
        if(owner_action!=510 && owner_action!=511 && owner_action!=512 && owner_action!=513) RETIRE();
        x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0))*static_cast<float>(58*facing_104)+owner_348->x_ec);
        double y_offset=lookup_orientation_sine_quantized_abs(static_cast<float>(-owner_348->rotation_12c-30.0))*58.0;
        y_f0=static_cast<float>(y_offset+(owner_348->y_f0+100.0));
        rotation_12c=owner_348->rotation_12c;
        if(owner_348->sequence_index_13e!=1) RETIRE();
        break;
    }
    case 3:
        rotation_12c += field_370;
        scale_x_11c += 0.01f;
        scale_y_120 = scale_x_11c;
        if(color_a_113 < 7) RETIRE();
        color_a_113 -= 7;
        color_g_111 -= 7;
        color_r_112 -= 7;
        params_340[1] *= 0.9f;
        motion_004.set_components(params_340[0], params_340[1]);
        MOVE();
        break;
    case 4: case 5: case 6: case 7:
        if(word_366 == 0) {
            short owner_action = owner_348->action_id_13c;
            if(owner_action!=510 && owner_action!=511 && owner_action!=512 && owner_action!=513) RETIRE();
            x_ec = owner_348->x_ec;
            y_f0 = static_cast<float>(owner_348->y_f0 + 135.0);
            rotation_12c = static_cast<float>(owner_348->rotation_12c + 75.0);
            advance_six(0);
            if(state_180) {
                owner_348->state_180 = state_180;
                if(++word_364 >= 10) { state_180 = 0; word_364 = 0; }
            }
            if(owner_348->sequence_index_13e != 1) {
                word_366 = 2;
                byte_184 = 0;
            }
        } else {
            rotation_12c -= 25.0f;
            if(color_a_113 < 30) RETIRE();
            color_a_113 -= 30;
            color_g_111 -= 30;
            color_r_112 -= 20;
        }
        break;
    }
    if(owner_348->word_186==0) {FINISH();}
    return;


}
case 817: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if(emit_repeated(0,3,7)) RETIRE();
        advance_six(0);
        if(time_counter_144%3==0) {

            packet_1e8[0]=static_cast<float>(RF(30)-15.0+params_340[0]+180.0);
            packet_1e8[1]=static_cast<float>(RF(15)+15.0);
            packet_1e8[2]=5.0f;
            spawn_unparented(817,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_1e8,3);
        }
        if(time_counter_144>=15) {
            WAVE(31);
            packet_2c8[0]=0.0f;packet_2c8[1]=0.0f;
            packet_2c8[2]=owner_348->byte_60d>=3?6.0f:1.0f;
            spawn_unparented(817,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2c8,3);
            packet_2c8[2]=2.0f;
            spawn_unparented(817,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2c8,3);
            for (count = 0; count < 6; ++count) {
                packet_2c8[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%360u)-180.0);
                packet_2c8[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%50u)*static_cast<double>(0.1f)+15.0);
                packet_2c8[2]=5.0f;
                if(packet_2c8[0]<0.0) word_364=1;else word_364=-1;
                SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),static_cast<unsigned char>(word_364),packet_2c8,3);
            }
            RETIRE();
        }
        params_340[1]*=0.9f;
        motion_004.set_components(params_340[0],params_340[1]);
        MOVE();
        break;
    }
    case 1: case 6:
        if(word_366 == 0) {
            unsigned char c = static_cast<unsigned char>(160 - static_cast<int>(lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144 * 12.0)) * -35.0));
            color_g_111 = c;
            color_r_112 = c;
            if(emit_repeated(1,4,5)) word_366 = 1;
            if(owner_348->action_id_13c >= 530 && owner_348->action_id_13c <= 534 && owner_348->sequence_index_13e == 0) word_366 = 1;
            if(byte_184<=0 || time_counter_144>20*((owner_348->byte_60d>=4)+3)) {
                word_366 = 1;
                color_g_111 = 255;
                color_r_112 = 255;
            } else {
                advance_six(0);
                if(state_180) {
                    if(state_180 == 4) byte_184 = 0;
                    if(++word_364>=5) {word_364=0;state_180=0;}
                }
            }
        } else {
            byte_184=0;
            scale_x_11c+=0.02f;scale_y_120=scale_x_11c;
            if(color_a_113<=10) RETIRE();
            color_a_113-=10;
            if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        }
        break;
    case 2:
        scale_x_11c+=0.25;scale_y_120=scale_x_11c;
        if(color_a_113<=20) RETIRE();
        color_a_113-=20;color_r_112-=20;color_g_111-=20;
        break;
    case 5: {
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        double cosine=lookup_orientation_cosine_quantized_abs(-params_340[0]);
        x_ec=static_cast<float>(cosine*(static_cast<double>(facing_104)*velocity_x_f4)+x_ec);
        double sine=lookup_orientation_sine_quantized_abs(-params_340[0]);
        y_f0=static_cast<float>(sine*(velocity_y_f8*0.25)+y_f0);
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<10) RETIRE();
        color_a_113-=10;
        if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
        break;
    }
    }
    if(advance_frame()) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
    return;


}
case 820: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: case 1: {
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150 && sequence_index_13e==0) {
            for (count = 0; count < 10; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            for (count = 0; count < 5; ++count) emit_effect(200,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        rotation_12c+=8.0;
        if(sequence_index_13e==0) velocity_y_f8-=0.75;
        if(x_ec>1380.0f || x_ec<-100.0) RETIRE();
        if(time_counter_144%3==0) {

            packet_bc[0]=static_cast<float>(mt19937_next_u32()%360u);
            packet_bc[1]=5.0f;
            packet_bc[2]=static_cast<float>(mt19937_next_u32()&3u);
            spawn_unparented(810,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_bc,3);
        }
        double y_before_height=y_f0;
        if(stage_surface_height()>=y_before_height) {
            velocity_x_f4=0.0f;velocity_y_f8=0.0f;
            packet_2f8[0] = 0.0f; packet_2f8[1] = 0.0f; packet_2f8[2] = 4.0f;
            emit_effect(127,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1);
            emit_effect(127,x_ec,y_f0,static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)),-1);
            packet_2f8[2]=8.0f;
            if(owner_348->byte_606>=1) packet_2f8[2]=9.0f;
            if(owner_348->byte_606>=3) packet_2f8[2]=10.0f;
            SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2f8,3);
            packet_2f8[2]=6.0f;
            SPAWN_OWNED(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2f8,3);
            WAVE(8);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_2f8[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_2f8[1]=static_cast<float>(speed+15.0);
                packet_2f8[2]=5.0f;
                spawn_unparented(820,x_ec,y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_2f8[0]) > 0.0f),packet_2f8,3);
            }
            RETIRE();
        }
        MOVE();
        break;
    }
    case 2:
        if(time_counter_144==5 && owner_348->byte_606>=1) {

            packet_328[0]=0.0f;packet_328[1]=0.0f;packet_328[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_328,3);
            packet_328[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_328,3);
            WAVE(8);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_328[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_328[1]=static_cast<float>(speed+15.0);
                packet_328[2]=5.0f;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_328[0]) > 0.0f),packet_328,3);
            }
            packet_328[0]=0.0f;packet_328[1]=0.0f;packet_328[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_328,3);
            packet_328[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+100.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_328,3);
            WAVE(8);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_328[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_328[1]=static_cast<float>(speed+15.0);
                packet_328[2]=5.0f;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_328[0]) > 0.0f),packet_328,3);
            }
        }
        if(time_counter_144==10 && owner_348->byte_606>=4) {

            packet_310[0]=0.0f;packet_310[1]=0.0f;packet_310[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_310,3);
            packet_310[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_310,3);
            WAVE(8);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_310[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_310[1]=static_cast<float>(speed+15.0);
                packet_310[2]=5.0f;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_310[0]) > 0.0f),packet_310,3);
            }
            packet_310[0]=0.0f;packet_310[1]=0.0f;packet_310[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_310,3);
            packet_310[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec+200.0),y_f0,static_cast<unsigned char>(facing_104),1,packet_310,3);
            WAVE(8);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_310[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_310[1]=static_cast<float>(speed+15.0);
                packet_310[2]=5.0f;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_310[0]) > 0.0f),packet_310,3);
            }
        }
        if(time_counter_144==10) RETIRE();
        break;
    case 3:
        if(time_counter_144>0 && time_counter_144%5==0 && time_counter_144<=60) {

            packet_31c[0]=0.0f;packet_31c[1]=0.0f;packet_31c[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet_31c,3);
            packet_31c[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet_31c,3);
            WAVE(8);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_31c[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_31c[1]=static_cast<float>(speed+15.0);
                packet_31c[2]=5.0f;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_31c[0]) > 0.0f),packet_31c,3);
            }
            packet_31c[0]=0.0f;packet_31c[1]=0.0f;packet_31c[2]=4.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-20*time_counter_144*facing_104),y_f0,static_cast<unsigned char>(facing_104),1,packet_31c,3);
            packet_31c[2]=6.0f;
            SPAWN_OWNED(820,static_cast<float>(x_ec-20*time_counter_144*facing_104),y_f0,static_cast<unsigned char>(facing_104),1,packet_31c,3);
            WAVE(1);
            for (float n = 0.0f; n < 12.0f; n += 1.0f) {
                packet_31c[0]=static_cast<float>(n*30.0 + RF(30));
                float speed=static_cast<float>(RF(50)*static_cast<double>(0.1f));
                packet_31c[1]=static_cast<float>(speed+15.0);
                packet_31c[2]=5.0f;
                SPAWN_OWNED(820,static_cast<float>(static_cast<double>(20*time_counter_144*facing_104)+x_ec),y_f0,static_cast<unsigned char>(facing_104),1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_31c[0]) > 0.0f),packet_31c,3);
            }
        }
        break;
    case 4:
        if(frame_index_140>=2) {
            scale_x_11c*=0.9f;scale_y_120*=0.9f;
            if(color_a_113<10) RETIRE();
            if(frame_timer_142>10) {
                color_a_113-=10;
                if(color_g_111>=20) {color_g_111-=20;color_r_112-=20;}
            }
        } else {
            if(state_180==6) {state_180=0;++byte_184;}
            if(state_180) {
                if(++word_368>10) {word_368=0;state_180=0;}
            }
            scale_x_11c=static_cast<float>((time_counter_144%2)*0.1f+1.0);
            scale_y_120=static_cast<float>(1.0+0.1f*(time_counter_144%2));
        }
        break;
    case 5:
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]*=0.95f;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(velocity_y_f8*0.25+y_f0);
        scale_x_11c+=0.01f;scale_y_120+=0.01f;
        if(color_a_113<4) RETIRE();
        color_a_113-=4;
        if(color_g_111>=4) {color_g_111-=4;color_r_112-=4;}
        break;
    case 6:
        scale_x_11c+=0.4f;scale_y_120+=0.4f;
        if(color_a_113<30) RETIRE();
        color_a_113-=30;color_r_112-=30;color_g_111-=30;
        break;
    case 7: {
        if(!related_34c) RETIRE();

        x_ec=related_34c->x_ec;
        y_f0=related_34c->y_f0;
        if(related_34c->sequence_index_13e>=2) RETIRE();
        break;
    }
    case 8: case 9: case 10:
        if(frame_index_140<2) {
            advance_six(0);advance_phase(10);
        }
        break;
    case 11:
        rotation_12c += 2.0;
        if(word_364 == 0) {
            if(color_a_113 <= 235) color_a_113 += 20;
            else color_a_113 = 255;
            if(owner_348->action_id_13c == 542 || owner_348->action_id_13c == 543) {
                if(owner_348->sequence_index_13e <= 1 || (owner_348->sequence_index_13e == 2 && owner_348->frame_index_140 <= 3)) {
                    x_ec = owner_348->x_ec;
                    y_f0 = owner_348->y_f0;
                } else {
                    word_364 = 1;
                }
            } else {
                word_364 = 1;
            }
        } else {
            if(color_a_113 >= 15) {
                color_a_113 -= 15;
            } else RETIRE();
        }
        break;
    }
    if(advance_frame()) retire();
    if(sequence_index_13e>0 && sequence_index_13e<7 && frame_timer_142==0) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==9) RETIRE();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==10) RETIRE();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==11) retire();
    return;


}
case 821: {

    if(sequence_index_13e==0) {
        if(emit_repeated(0,3,7)) RETIRE();
        velocity_y_f8-=1.0;
        double next_y=static_cast<double>(velocity_y_f8)+y_f0;
        if(stage_surface_height()>=next_y) {
            select_sequence(3);
            velocity_y_f8=0.0f;velocity_x_f4=0.0f;y_f0=0.0f;
            return;
        }
        rotation_12c+=8.0;
        y_f0+=velocity_y_f8;
        x_ec=facing_104*velocity_x_f4+x_ec;
    }
    if(sequence_index_13e==3) {
        signed char level=owner_348->byte_60a;
        int limit=2;
        if(level>=2) limit=3;
        if(level>=4) ++limit;
        if(time_counter_144%6==0 && word_364<=limit) {
            WAVE(27);
            packet_274[0] = 5.0f; packet_274[1] = 9.0f;
            if(owner_348->byte_60a>=2) packet_274[1]=11.0f;
            if(owner_348->byte_60a>=3) packet_274[1]=13.0f;
            if(owner_348->byte_60a>=4) packet_274[1]=18.0f;
            spawn_unparented(821,static_cast<float>(20*time_counter_144*facing_104+x_ec),y_f0,static_cast<unsigned char>(facing_104),1,packet_274,2);
            ++word_364;
        }
        if(word_364>limit) RETIRE();
    }
    if(sequence_index_13e==5) {
        velocity_y_f8-=0.15f;
        if(frame_index_140==1) velocity_y_f8*=0.95f;
        if(velocity_y_f8<=0.5) velocity_y_f8=0.5f;
        float scale=static_cast<float>(static_cast<double>(0.9f)-0.1f*(time_counter_144%3));
        scale_x_11c=scale;scale_y_120=scale;
        advance_six(0);
        if(time_counter_144>=15) {
            velocity_y_f8-=0.2f;
            if(velocity_y_f8<=0.5) velocity_y_f8=0.5f;
            byte_184=0;
            if(color_a_113<=10) RETIRE();
            color_a_113-=10;color_r_112-=10;color_g_111-=10;
        }
        if(time_counter_144%3==0 && time_counter_144<20) {
            packet_32c[0] = 6.0f;
            spawn_unparented(821,static_cast<float>(RF(60)+static_cast<double>(x_ec)-30.0),static_cast<float>(RF(60)+static_cast<double>(y_f0)-30.0),static_cast<unsigned char>(facing_104),1,packet_32c,1);
        }
        y_f0+=velocity_y_f8;
    }
    if(sequence_index_13e==6) {
        scale_x_11c*=0.98f;scale_y_120=scale_x_11c;
        if(color_a_113<=10) RETIRE();
        color_a_113-=10;color_r_112-=10;color_g_111-=10;
        velocity_y_f8+=0.05f;y_f0=velocity_y_f8+y_f0;
    }
    if(sequence_index_13e==7) {
        scale_x_11c+=0.1f;scale_y_120=0.1f+scale_y_120;
        if(color_a_113<=10) RETIRE();
        color_a_113-=10;color_r_112-=10;color_g_111-=10;
    }
    if(sequence_index_13e==8) {
        scale_x_11c=0.05f+scale_x_11c;scale_y_120=scale_x_11c;
        if(color_a_113<=8) RETIRE();
        color_a_113-=8;color_r_112-=8;color_g_111-=8;
    }
    FINISH();


}
case 822: {
    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if(emit_repeated(0,4,5)) RETIRE();
        if(word_374 == 0) {
            MarisaSpawnOwnerView *owner = owner_348;
            MarisaFrameDataView *fd = owner->frame_data_158;
            if(fd->type_a0 == 1) {
                if(abs_float((owner->facing_104 * fd->offset_x_88 + owner->x_ec) - x_ec) <= 100.0 &&
                   abs_float((owner->y_f0 - fd->offset_y_8c) - y_f0) <= 100.0) {
                    word_374 = 20;
                    velocity_x_f4 = static_cast<float>(owner_348->facing_104 * facing_104 * 3);
                    velocity_y_f8 = 6.0f;
                    owner_348->dispatch_event(1);
                    emit_effect(1, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                }
            }
            MarisaSpawnOwnerView *o2 = owner_348;
            MarisaFrameDataView *f2 = o2->frame_data_158;
            if(f2->type_a0 == 2) {
                if(abs_float((o2->facing_104 * f2->offset_x_88 + o2->x_ec) - x_ec) <= 100.0 &&
                   abs_float((o2->y_f0 - f2->offset_y_8c) - y_f0) <= 100.0) {
                    word_374 = 20;
                    velocity_x_f4 = static_cast<float>(owner_348->facing_104 * facing_104 * 5);
                    velocity_y_f8 = 9.0f;
                    owner_348->dispatch_event(2);
                    emit_effect(2, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                }
            }
            MarisaSpawnOwnerView *o3 = owner_348;
            MarisaFrameDataView *f3 = o3->frame_data_158;
            if(f3->type_a0 == 3) {
                if(abs_float((o3->facing_104 * f3->offset_x_88 + o3->x_ec) - x_ec) <= 100.0 &&
                   abs_float((o3->y_f0 - f3->offset_y_8c) - y_f0) <= 100.0) {
                    word_374 = 20;
                    velocity_x_f4 = static_cast<float>(owner_348->facing_104 * facing_104 * 8);
                    velocity_y_f8 = 12.0f;
                    owner_348->dispatch_event(3);
                    emit_effect(3, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                }
            }
        } else {
            if(--word_374 < 0) word_374 = 0;
        }
        rotation_12c += 8.0;
        double cur_y = y_f0;
        if(stage_surface_height() < cur_y) {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - static_cast<double>(0.35f));
        } else {
            if(velocity_x_f4 > 0.0f) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 - static_cast<double>(0.1f));
                if(velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
            }
            if(velocity_x_f4 < 0.0f) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 + static_cast<double>(0.1f));
                if(velocity_x_f4 > 0.0f) velocity_x_f4 = 0.0f;
            }
        }
        if(velocity_y_f8 < 0.0f) {
            double y2 = y_f0;
            if(stage_surface_height() > y2) {
                if(velocity_y_f8 > -2.0f) {
                    WAVE(37);
                    velocity_y_f8 = 0.0f;
                } else {
                    WAVE(37);
                    velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(0.85f));
                    velocity_y_f8 = static_cast<float>(velocity_y_f8 * static_cast<double>(-0.8f));
                }
            }
        }
        if(facing_104 > 0) {
            if(x_ec > 1280.0f && velocity_x_f4 > 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
            if(x_ec < 0.0f && velocity_x_f4 < 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
        }
        if(facing_104 < 0) {
            if(x_ec > 1280.0f && velocity_x_f4 < 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
            if(x_ec < 0.0f && velocity_x_f4 > 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
        }
        if(time_counter_144 >= 120) {
            if(blend_mode_114 == 0) blend_mode_114 = 3;
            add_r_11a = static_cast<unsigned char>((time_counter_144 - 120) * 4);
            add_b_118 = add_r_11a;
            add_g_119 = add_r_11a;
        }
        if(time_counter_144 >= 180) {
            velocity_x_f4 = 0.0f; velocity_y_f8 = 0.0f;
            packet_2e0[0] = 0.0f; packet_2e0[1] = 0.0f; packet_2e0[2] = 4.0f;
            emit_effect(127, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1);
            emit_effect(127, x_ec, y_f0, static_cast<unsigned char>(-facing_104), -1);
            packet_2e0[2] = 1.0f;
            SPAWN_OWNED(822, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2e0, 3);
            packet_2e0[2] = 3.0f;
            SPAWN_OWNED(822, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2e0, 3);
            WAVE(8);
            packet_2e0[2] = 2.0f;
            for (count = 0; count < 6; ++count) {
                packet_2e0[0] = static_cast<float>(static_cast<float>(mt19937_next_u32() % 360u) - 180.0);
                packet_2e0[1] = static_cast<float>(static_cast<float>(mt19937_next_u32() % 50u) * static_cast<double>(0.1f) + 25.0);
                if(packet_2e0[0] < 0.0) word_364 = 1; else word_364 = -1;
                SPAWN_OWNED(822, x_ec, y_f0, static_cast<unsigned char>(facing_104), static_cast<unsigned char>(word_364), packet_2e0, 3);
            }
            RETIRE();
        }
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        break;
    }
    case 1:
        if(time_counter_144 >= 20) {
            byte_184 = 0;
            scale_x_11c *= 0.92f;
            scale_y_120 *= 0.92f;
            if(color_a_113 < 10) RETIRE();
            if(time_counter_144 >= 30) {
                color_a_113 -= 10;
                if(color_g_111 >= 20) { color_g_111 -= 20; color_r_112 -= 20; }
            }
        }
        break;
    case 2:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] -= 0.5;
        if(params_340[1] < 0.5f) params_340[1] = 0.5f;
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 = static_cast<float>(velocity_y_f8 * 0.25 + y_f0);
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if(color_a_113 < 10) RETIRE();
        color_a_113 -= 10;
        if(color_g_111 >= 20) { color_g_111 -= 20; color_r_112 -= 20; }
        break;
    case 3:
        scale_x_11c += 0.4f;
        scale_y_120 += 0.4f;
        if(color_a_113 < 30) RETIRE();
        color_a_113 -= 30;
        color_r_112 -= 30;
        color_g_111 -= 30;
        break;
    }
    FINISH();
}
case 825: {

    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3: {
        if(state_180==5) RETIRE();
        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 4; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }

        rotation_12c+=8.0;
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[0]*=0.98f;params_340[1]+=0.75;
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-400.0) RETIRE();
        if(frame_timer_142<=45 && state_180==0) {MOVE();FINISH();}
        packet_1d0[0] = 0.0f; packet_1d0[1] = 0.0f; packet_1d0[2] = 7.0f;
        spawn_unparented(825,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_1d0,3);
        select_sequence(6);
        return;
    }
    case 4: {
        if(time_counter_144%8!=0) {
            packet_f8[0] = 0.0f; packet_f8[1] = 0.0f; packet_f8[2] = 5.0f;
            spawn_parented(810,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_f8,3);
        }

        if(owner_348->action_id_13c<=559 || owner_348->action_id_13c>=564) RETIRE();
        if(owner_348->action_id_13c==560 || owner_348->action_id_13c==561) {
            if(owner_348->sequence_index_13e>=4) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-24*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+95.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-12*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(18*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(36*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(38*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(38*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+85.0);
            }
        }
        if(owner_348->action_id_13c==562 || owner_348->action_id_13c==563) {
            if(owner_348->sequence_index_13e>=4) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-23*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+107.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-21*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+96.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(15*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+95.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(45*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+105.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+103.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+103.0);
            }
        }
        scale_x_11c=static_cast<float>((time_counter_144%2)*static_cast<double>(0.2f)+0.9f);
        scale_y_120=scale_x_11c;
        break;
    }
    case 5:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.4f;scale_y_120=scale_x_11c;
        if(color_a_113>=30) color_a_113-=30; else RETIRE();
        break;
    case 6:
        scale_x_11c*=0.8f;scale_y_120=scale_x_11c;
        if(time_counter_144>=30) RETIRE();
        break;
    case 7:
        scale_x_11c+=0.4f;scale_y_120=scale_x_11c;
        if(color_a_113>=30) color_a_113-=30; else RETIRE();
        break;
    }
    FINISH();


}
case 826: {

    if(sequence_index_13e==0 || sequence_index_13e==1 || sequence_index_13e==6 || sequence_index_13e==7) {
        if(word_364%3==0) state_180=0;
        if(word_364%6==0) {
            packet_218[0] = 0.0f; packet_218[1] = 0.0f; packet_218[2] = 3.0f;
            spawn_parented(826,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_218,3);
        }

        if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
            for (count = 0; count < 40; ++count)
                emit_effect(201,static_cast<float>(RF(15)+(static_cast<double>(30*count*facing_104)+x_ec)),y_f0,static_cast<unsigned char>(facing_104),1);
            RETIRE();
        }
        if((owner_348->action_id_13c==565 || owner_348->action_id_13c==566) && owner_348->sequence_index_13e<4) {
            x_ec=static_cast<float>(44*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+85.0);
        } else if((owner_348->action_id_13c==567 || owner_348->action_id_13c==568) && owner_348->sequence_index_13e<4) {
            x_ec=static_cast<float>(48*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+104.0);
        } else {
            if(sequence_index_13e<2) select_sequence(2);else select_sequence(8);
            return;
        }
        ++word_364;
    }
    if(sequence_index_13e==2 || sequence_index_13e==8) {
        byte_184=0;scale_y_120*=0.8f;scale_x_11c+=0.1f;
        if(time_counter_144==40) RETIRE();
    }
    if(sequence_index_13e==3) {
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.3f;scale_y_120=scale_x_11c;
        if(color_a_113<20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==4) {
        if(time_counter_144%2==0) {
            packet_a4[0] = 0.0f; packet_a4[1] = 0.0f; packet_a4[2] = 5.0f;
            spawn_parented(826,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_a4,3);
        }

        if(owner_348->action_id_13c<=564 || owner_348->action_id_13c>=569) RETIRE();
        if(owner_348->action_id_13c==565 || owner_348->action_id_13c==566) {
            if(owner_348->sequence_index_13e>=3) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-24*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+95.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-12*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(18*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+80.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(86*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(88*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+85.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(88*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+85.0);
            }
        }
        if(owner_348->action_id_13c==567 || owner_348->action_id_13c==568) {
            if(owner_348->sequence_index_13e>=3) RETIRE();
            if(owner_348->sequence_index_13e==1) {
                x_ec=static_cast<float>(owner_348->x_ec-23*facing_104);
                y_f0=static_cast<float>(owner_348->y_f0+107.0);
            }
            if(owner_348->sequence_index_13e==2) {
                if(owner_348->frame_index_140==0) {
                    x_ec=static_cast<float>(owner_348->x_ec-21*facing_104);
                    y_f0=static_cast<float>(owner_348->y_f0+96.0);
                }
                if(owner_348->frame_index_140==1) {
                    x_ec=static_cast<float>(static_cast<double>(15*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+95.0);
                }
                if(owner_348->frame_index_140==2) {
                    x_ec=static_cast<float>(static_cast<double>(95*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+105.0);
                }
                if(owner_348->frame_index_140>=3) {
                    x_ec=static_cast<float>(static_cast<double>(97*facing_104)+owner_348->x_ec);
                    y_f0=static_cast<float>(owner_348->y_f0+103.0);
                }
            }
            if(owner_348->sequence_index_13e==3) {
                x_ec=static_cast<float>(static_cast<double>(97*facing_104)+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+103.0);
            }
        }
        scale_x_11c=static_cast<float>((time_counter_144%2)*static_cast<double>(0.2f)+0.9f);
        scale_y_120=scale_x_11c;
    }
    if(sequence_index_13e==5) {
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        scale_x_11c+=0.4f;scale_y_120=scale_x_11c;
        if(color_a_113>=30) color_a_113-=30; else RETIRE();
    }
    switch(sequence_index_13e) {
    case 9:
        rotation_12c = RF(360);
        if(emit_repeated(0,0,0)) RETIRE();
        if(related_34c) {
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if(related_34c->word_364 != 0) {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
                if(scale_x_11c < 0.01f) RETIRE();
            } else {
                if(time_counter_144 % 6 == 0) {
                    packet_1a0[0] = 0.0f; packet_1a0[1] = 0.0f; packet_1a0[2] = 3.0f;
                    spawn_parented(826, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_1a0, 3);
                }
            }
        } else {
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
            if(scale_x_11c < 0.01f) RETIRE();
        }
        break;
    case 10:
        field_370 -= 20.0f;
        field_374 += params_340[1];
        if(word_364 == 0) {
            params_340[1] += 3.0f;
            publish_bounds(-50, static_cast<int>(scale_y_120 * 35.0), static_cast<int>(field_374), static_cast<int>(scale_y_120 * -35.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
            advance_six(0);
            if(state_180 != 0 && ++word_366 >= 3) {
                state_180 = 0;
                word_366 = 0;
            }
            if(advance_phase(2)) {
                byte_184 = 0;
                word_364 = 1;
                return;
            }
            if(byte_184 <= 0) {
                word_364 = 1;
                return;
            }
            if((owner_348->action_id_13c == 565 || owner_348->action_id_13c == 566) && owner_348->sequence_index_13e < 4) {
                x_ec = static_cast<float>(94 * facing_104 + owner_348->x_ec);
                y_f0 = static_cast<float>(owner_348->y_f0 + 85.0);
            } else if((owner_348->action_id_13c == 567 || owner_348->action_id_13c == 568) && owner_348->sequence_index_13e < 4) {
                x_ec = static_cast<float>(98 * facing_104 + owner_348->x_ec);
                y_f0 = static_cast<float>(owner_348->y_f0 + 104.0);
            } else {
                word_364 = 1;
                return;
            }
            if(owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                for(count = 0; count < 40; ++count) {
                    emit_effect(201, static_cast<float>(RF(15) + (static_cast<double>(30 * count * facing_104) + x_ec)), y_f0, static_cast<unsigned char>(facing_104), 1);
                    if(scale_x_11c * 256.0 > 30 * count) count = 40;
                }
                RETIRE();
            }
        } else {
            params_340[1] *= 0.8f;
            byte_184 = 0;
            scale_y_120 *= 0.85f;
            if(scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    case 11: {
        rotation_12c = RF(360);
        if(!related_34c) RETIRE();
        float dist = related_34c->field_374;
        x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-related_34c->rotation_12c) * dist * related_34c->facing_104 + related_34c->x_ec);
        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->rotation_12c) * dist + related_34c->y_f0);
        if(related_34c->word_364 != 0) {
            scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.8f));
            if(scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    }
    }
    if(advance_frame()) retire();
    if(sequence_index_13e == 10) set_crop_rect(field_370, 0.0f, field_374, 256.0f);
    return;


}
case 827: {

    if(state_180==5) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if(time_counter_144==0) replace_secondary(989,5.0f,30,1,2);
        params_340[0]-=1.5;velocity_x_f4=params_340[0];
        double cosine=lookup_orientation_cosine_quantized_abs(field_370);
        velocity_y_f8=static_cast<float>(cosine*params_340[1]);
        field_370+=10.0;
        if(field_370>180.0) {
            velocity_x_f4=0.0f;velocity_y_f8=0.0f;color_a_113=0;
            if(!(field_374>=20.0)) RETIRE();
            set_secondary_alpha(static_cast<unsigned char>(field_374));
            field_374-=20.0;
        } else {
            if(emit_repeated(0,0,4)) RETIRE();
        }
        x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
        break;
    }
    case 1:
        if(scale_x_11c<1.0) {
            scale_x_11c+=0.2f;
            if(scale_x_11c>=1.0) {scale_x_11c=1.0f;byte_184=4;}
            scale_y_120=scale_x_11c;
            break;
        }
        advance_six(0);
        if(state_180) {
            if(state_180 == 4) byte_184 = 0;
            if(word_364<3) ++word_364;
            else {word_364=0;state_180=0;}
        }
        if(time_counter_144<45 && byte_184>0) {

            packet_e0[0]=RF(360);
            float speed=static_cast<float>(RF(250)*static_cast<double>(0.01f));
            packet_e0[1]=static_cast<float>(speed+10.0);
            packet_e0[2]=5.0f;
            spawn_unparented(827,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_e0,3);
            break;
        }
        byte_184=0;
        if(color_a_113>=10) color_a_113-=10; else RETIRE();
        break;
    case 2:case 3:
        scale_x_11c+=0.3f;scale_y_120+=0.3f;
        if(color_a_113>=20) color_a_113-=20; else RETIRE();
        break;
    case 4: {
        field_370+=10.0;
        if(field_370>=180.0) {
            WAVE(35);
            packet_2ec[0] = 0.0f; packet_2ec[1] = 0.0f; packet_2ec[2] = 1.0f;
            spawn_unparented(827,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2ec,3);
            packet_2ec[2]=2.0f;
            spawn_unparented(827,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_2ec,3);
            packet_2ec[2]=3.0f;
            spawn_unparented(827,x_ec,stage_surface_height(),static_cast<unsigned char>(facing_104),-1,packet_2ec,3);
            for(float n = 0.0f; n < 8.0f; n += 1.0f) {
                packet_2ec[0] = static_cast<float>(n * 45.0); packet_2ec[1] = 8.0f; packet_2ec[2] = 7.0f;
                spawn_unparented(827, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2ec, 3);
            }
            RETIRE();
        }
        if(owner_348->check_469ef0()) RETIRE();
        params_340[0]-=1.5;velocity_x_f4=params_340[0];
        MOVE();break;
    }
    case 5:
        scale_x_11c*=0.99f;scale_y_120=scale_x_11c;
        if(color_a_113<10) RETIRE();color_a_113-=10;
        params_340[1]*=0.9f;
        if(params_340[1]<0.5) params_340[1]=0.5f;
        motion_004.set_components(params_340[0],params_340[1]);
        MOVE();break;
    case 6: {
        if(time_counter_144==0) replace_secondary(989,5.0f,30,1,2);
        params_340[0]-=1.5;velocity_x_f4=params_340[0];
        double cosine=lookup_orientation_cosine_quantized_abs(field_370);
        velocity_y_f8=static_cast<float>(cosine*params_340[1]);
        field_370+=10.0;
        if(field_370>180.0) {
            velocity_x_f4=0.0f;velocity_y_f8=0.0f;color_a_113=0;
            if(!(field_374>=20.0)) RETIRE();
            set_secondary_alpha(static_cast<unsigned char>(field_374));
            field_374-=20.0;
        } else {
            if(owner_348->action_id_13c>49 && owner_348->action_id_13c<150) {
                for (count = 0; count < 4; ++count) emit_effect(201,x_ec,y_f0,static_cast<unsigned char>(facing_104),1);
                RETIRE();
            }
        }
        x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
        break;
    }
    case 7: {
        const double angle = rotation_12c;
        rotation_12c = static_cast<float>(angle + field_370);
        field_370 -= 0.5;
        if(field_370 <= 2.0f) field_370 = 2.0f;
        if(word_364 == 0) {
            if(emit_repeated(0,0,4)) RETIRE();
            params_340[1] *= 0.98f;
            advance_six(5);
            if(time_counter_144 <= 10) {
                if(time_counter_144 == 10) byte_184 = 1;
            } else if(byte_184 <= 0 || time_counter_144 >= word_366) {
                byte_184 = 0;
                word_364 = 1;
                return;
            }
        } else {
            params_340[1] *= 0.92f;
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.95f));
            if(color_a_113 < 10) RETIRE();
            color_a_113 -= 10;
            color_b_110 -= 10;
            color_r_112 -= 10;
        }
        motion_004.set_components(params_340[0], params_340[1]);
        MOVE();
        break;
    }
    }
    FINISH();


}
case 848: {

    switch(sequence_index_13e){case 0: {

        x_ec=owner_348->x_ec;y_f0=owner_348->y_f0;
        short action=owner_348->action_id_13c;
        if(action!=322 && action!=418 && action!=696) RETIRE();
    } break; case 1: {

        if(params_340[1]==0.0) {

            if(owner_348->action_id_13c==307 && owner_348->frame_index_140>4) {
                x_ec=static_cast<float>(67*facing_104+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+110.0);
            }
        }
        if(params_340[1]==1.0) {

            if(owner_348->action_id_13c==308 && owner_348->frame_index_140>4) {
                x_ec=static_cast<float>(30*facing_104+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+30.0);
            }
        }
        if(params_340[1]==2.0) {

            if(owner_348->action_id_13c==408 && owner_348->sequence_index_13e>0) {
                x_ec=static_cast<float>(106*facing_104+owner_348->x_ec);
                y_f0=static_cast<float>(owner_348->y_f0+103.0);
            }
        }
    } break; case 2: {
        motion_004.set_components(params_340[0],params_340[1]);
        params_340[1]-=0.5;if(params_340[1]<0.5) params_340[1]=0.5f;
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(velocity_y_f8*0.25+y_f0);
        rotation_12c=field_374+rotation_12c;
        scale_x_11c+=0.02f;scale_y_120=scale_x_11c;
        if(time_counter_144>=0) {
            if(color_a_113<=5) RETIRE();color_a_113-=5;
        }
        x_ec=facing_104*velocity_x_f4+x_ec;
        y_f0=static_cast<float>(0.25*velocity_y_f8+y_f0);
    }
    break;}
    if(owner_348->word_186==0) {
        if(advance_frame()) retire();
        if(time_counter_144==0) {
            if(frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) retire();
            if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2) retire();
        }
        if(sequence_index_13e==1 && frame_timer_142==0 && frame_index_140==3) {

            packet_188[0]=RF(360);float speed=static_cast<float>(RF(10)*static_cast<double>(0.1f));packet_188[1]=static_cast<float>(speed+1.0);packet_188[2]=2.0f;
            spawn_unparented(848,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_188,3);
        }
    }
    return;

}
case 849: {

    if(sequence_index_13e==0) {

        x_ec=static_cast<float>(109*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+84.0);
        if(owner_348->action_id_13c!=500 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==1) {

        x_ec=static_cast<float>(61*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+232.0);
        short action=owner_348->action_id_13c;
        if((action!=520 && action!=521) || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==2) {

        x_ec=static_cast<float>(61*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+232.0);
        if(owner_348->action_id_13c!=606 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==3 || sequence_index_13e==4 || sequence_index_13e==5) {
        byte_17c=5;
        if(state_180==6) {++byte_184;state_180=0;}
        if(state_180) {
            if(++word_364>5) {state_180=0;word_364=0;}
        }
        position_relative_to_owner(38,54);

        if((owner_348->action_id_13c==525 && owner_348->sequence_index_13e==1) || (owner_348->action_id_13c==526 && owner_348->sequence_index_13e==1)) {}
        else RETIRE();
    }
    if(owner_348->word_186==0) {FINISH();}
    return;


}
case 850: {

    switch(sequence_index_13e) {
    case 0: {
        advance_six(0);
        if(time_counter_144%3==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=600 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>60) next_sequence_block();
        scale_y_120-=0.01f;
        break;
    }
    case 1:
        scale_y_120*=0.8f;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        x_ec=static_cast<float>(30*facing_104+x_ec);
        break;
    case 2: {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=600 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>40) next_sequence_block();
        break;
    }
    case 3:
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113>10) color_a_113-=10; else RETIRE();
        break;
    case 4: {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        scale_y_120+=0.1f;scale_x_11c+=0.05f;
        if(color_a_113>15) color_a_113-=15; else RETIRE();
        break;
    }
    }
    FINISH();

}
case 851: {

    switch(sequence_index_13e) {
    case 0: {
        advance_six(0);
        scale_y_120=static_cast<float>(lookup_orientation_sine_quantized_abs(field_370));

        rotation_12c+=params_340[1];
        params_340[1]*=0.9f;
        if(params_340[1]>-0.3f && params_340[1]<0.0) params_340[1]=-0.3f;
        if(params_340[1]<0.3f && params_340[1]>0.0) params_340[1]=0.3f;
        if(field_370<90.0f) field_370+=9.0;
        else {
            if(time_counter_144%3==0) {byte_184=1;state_180=0;}

            x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(owner_348->y_f0+87.0);
            if(owner_348->action_id_13c!=601 || owner_348->sequence_index_13e!=1) next_sequence_block();
            if(time_counter_144>=90) next_sequence_block();
            scale_y_120-=0.01f;
        }
        break;
    }
    case 1: {

        rotation_12c+=params_340[1];
        params_340[1]*=0.9f;
        if(params_340[1]>-0.3f && params_340[1]<0.0) params_340[1]=-0.3f;
        if(params_340[1]<0.3f && params_340[1]>0.0) params_340[1]=0.3f;
        scale_y_120*=0.8f;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        motion_004.set_components(rotation_12c,30.0f);
        break;
    }
    case 2: {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+87.0);
        if(owner_348->action_id_13c!=601 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>=90) next_sequence_block();
        break;
    }
    case 3:
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113>10) color_a_113-=10; else RETIRE();
        break;
    }
    FINISH();


}
case 852: {

    if(sequence_index_13e==0) {
        advance_six(0);
        if(scale_y_120<1.5f) scale_y_120+=0.25;
        else if(time_counter_144%3==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+150.0);
        if(owner_348->action_id_13c!=602 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>90) next_sequence_block();
        scale_y_120+=0.001f;
    }
    if(sequence_index_13e==1) {
        scale_y_120*=0.75;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        motion_004.set_components(-30.0f,10.0f);
        MOVE();
    }
    if(sequence_index_13e==2) {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+150.0);
        if(owner_348->action_id_13c!=602 || owner_348->sequence_index_13e!=1) next_sequence_block();
        if(time_counter_144>70) next_sequence_block();
    }
    if(sequence_index_13e==3) {
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113<=10) RETIRE();color_a_113-=10;
    }
    if(sequence_index_13e==4) {

        x_ec=static_cast<float>(25*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+150.0);
        scale_y_120+=0.15f;scale_x_11c+=0.15f;
        if(color_a_113<=20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==5) {
        motion_004.set_components(-30.0f,60.0f);MOVE();
        rotation_12c+=30.0;scale_y_120+=0.4f;scale_x_11c+=0.4f;
        if(color_a_113>20) color_a_113-=20; else RETIRE();
    }
    FINISH();

}
case 853: {

    if(sequence_index_13e==0) {
        advance_six(0);
        if(scale_y_120<1.5f) scale_y_120+=0.25;
        else if(time_counter_144%3==0) {byte_184=1;state_180=0;}

        x_ec=static_cast<float>((owner_348->velocity_x_f4+30.0)*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>((owner_348->y_f0+54.0)+owner_348->velocity_y_f8);
        if(owner_348->action_id_13c!=603 || (owner_348->sequence_index_13e!=3 && owner_348->sequence_index_13e!=2)) next_sequence_block();
        if(time_counter_144>90) next_sequence_block();
        rotation_12c=owner_348->field_7dc;
    }
    if(sequence_index_13e==1) {
        scale_y_120*=0.75;scale_x_11c+=0.2f;
        if(time_counter_144==40) RETIRE();
        motion_004.set_components(rotation_12c,10.0f);
        MOVE();
    }
    if(sequence_index_13e==2) {

        x_ec=static_cast<float>((owner_348->velocity_x_f4+30.0)*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>((owner_348->y_f0+54.0)+owner_348->velocity_y_f8);
        if(owner_348->action_id_13c!=603 || (owner_348->sequence_index_13e!=3 && owner_348->sequence_index_13e!=2)) next_sequence_block();
        if(time_counter_144>70) next_sequence_block();
        rotation_12c=owner_348->field_7dc;
    }
    if(sequence_index_13e==3) {
        scale_y_120-=0.01f;scale_x_11c-=0.01f;
        if(color_a_113<=10) RETIRE();color_a_113-=10;
    }
    if(sequence_index_13e==4) {

        x_ec=static_cast<float>((owner_348->velocity_x_f4+30.0)*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>((owner_348->y_f0+54.0)+owner_348->velocity_y_f8);
        scale_y_120+=0.15f;scale_x_11c+=0.15f;
        if(color_a_113<=20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==5) {
        rotation_12c+=30.0;scale_y_120+=0.4f;scale_x_11c+=0.4f;
        if(color_a_113<=20) RETIRE();color_a_113-=20;
    }
    if(sequence_index_13e==10) {

        rotation_12c+=2.0;
        if(owner_348->action_id_13c!=603) RETIRE();
        if(owner_348->sequence_index_13e==0) {
            scale_x_11c=static_cast<float>(1.0-field_370);scale_y_120=scale_x_11c;
            field_370*=0.8f;
            packet_8c[0] = rotation_12c; packet_8c[1] = scale_x_11c; packet_8c[2] = 11.0f;
            spawn_unparented(853,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1,packet_8c,3);
        } else {
            if(color_a_113<=5) RETIRE();color_a_113-=5;color_g_111-=5;color_r_112-=5;
        }
    }
    if(sequence_index_13e==11) {
        scale_x_11c+=0.05f;scale_y_120=scale_x_11c;
        if(color_a_113<=50) RETIRE();color_a_113-=50;color_g_111-=50;color_r_112-=50;
    }
    FINISH();


}
case 854: {
    switch (sequence_index_13e) {
    case 0: case 1: case 2: case 3: case 4:
        if (word_364 == 0) {
            if (time_counter_144 % 30 == 0) {
                packet_170[0] = 0.0f; packet_170[1] = 0.0f; packet_170[2] = 5.0f;
                spawn_parented(854, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_170, 3);
            }
            params_340[0] += field_374;
            field_374 -= 0.1f;
            if (field_374 < 3.0f) field_374 = 3.0f;
            params_340[1] += field_370;
            field_370 -= 0.5;
            if (field_370 <= 0.25f) field_370 = 0.25f;
            if (owner_348->action_id_13c == 604) {
                x_ec = static_cast<float>(
                    owner_348->facing_104 * (params_340[1] * 0.5 * lookup_orientation_cosine_quantized_abs(-params_340[0]) + owner_348->frame_data_158->offset_x_98)
                    + owner_348->x_ec);
                y_f0 = static_cast<float>(
                    (owner_348->y_f0 - owner_348->frame_data_158->offset_y_9c)
                    + lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1]);
                if (owner_348->sequence_index_13e == 4) word_364 = 1;
            } else {
                word_364 = 1;
            }
            if (lookup_orientation_cosine_quantized_abs(-params_340[0]) > 0.0) byte_358 = -1;
            else byte_358 = 1;
        } else {
            velocity_y_f8 -= 0.15f;
            if (color_a_113 < 6) RETIRE();
            color_a_113 -= 6;
            y_f0 += velocity_y_f8;
        }
        break;
    case 5:
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.025f));
        if (color_a_113 < 5) RETIRE();
        color_a_113 -= 5;
        color_g_111 -= 5;
        color_r_112 -= 5;
        if (!related_34c) RETIRE();
        x_ec = related_34c->x_ec;
        y_f0 = related_34c->y_f0;
        break;
    case 6:
        rotation_12c = RF(360);
        if (related_34c) {
            byte_358 = related_34c->byte_358;
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (related_34c->word_364 == 0) break;
        }
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
        if (scale_x_11c < 0.01f) RETIRE();
        break;
    case 7:
        field_370 -= 20.0;
        field_374 += field_378;
        if (word_364 == 0) {
            if (!related_34c) RETIRE();
            byte_358 = related_34c->byte_358;
            rotation_12c = params_340[0] = static_cast<float>(lookup_orientation_sine_quantized_abs(related_34c->params_340[0]) * owner_348->field_7dc);
            x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * 50.0 * facing_104 + related_34c->x_ec);
            y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * 50.0 + related_34c->y_f0);
            scale_y_120 = static_cast<float>(1.0 - lookup_orientation_cosine_quantized_abs(-related_34c->params_340[0]) * 0.25);
            if (related_34c->word_364 == 1) word_364 = 1;
            field_378 += 3.0;
            publish_bounds(0, static_cast<int>(scale_y_120 * 35.0), static_cast<int>(field_374), static_cast<int>(scale_y_120 * -35.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
            advance_six(0);
            if (state_180 != 0 && ++word_366 >= 19) {
                byte_184 = 1;
                state_180 = 0;
                word_366 = 0;
            }
            if (!related_34c) RETIRE();
            if (related_34c->word_364 == 1) word_364 = 1;
        } else {
            field_378 = static_cast<float>(field_378 * static_cast<double>(0.8f));
            byte_184 = 0;
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.85f));
            if (scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    case 8: {
        rotation_12c = RF(360);
        if (!related_34c) RETIRE();
        byte_358 = related_34c->byte_358;
        float len = related_34c->field_374;
        x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-related_34c->rotation_12c) * len * related_34c->facing_104 + related_34c->x_ec);
        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->rotation_12c) * len + related_34c->y_f0);
        if (related_34c->word_364 != 0) {
            scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.8f));
            if (scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    }
    case 9:
        field_370 -= 20.0;
        field_374 += field_378;
        if (word_364 == 0) {
            if (!related_34c) RETIRE();
            byte_358 = related_34c->byte_358;
            rotation_12c = params_340[0] = static_cast<float>(lookup_orientation_sine_quantized_abs(related_34c->params_340[0]) * owner_348->field_7dc);
            x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * 50.0 * facing_104 + related_34c->x_ec);
            y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * 50.0 + related_34c->y_f0);
            scale_y_120 = static_cast<float>(0.25 - lookup_orientation_cosine_quantized_abs(-related_34c->params_340[0]) * static_cast<double>(0.1f));
            if (related_34c->word_364 == 1) word_364 = 1;
            field_378 += 3.0;
            if (!related_34c) RETIRE();
            if (related_34c->word_364 == 1) word_364 = 1;
        } else {
            field_378 = static_cast<float>(field_378 * static_cast<double>(0.8f));
            byte_184 = 0;
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.85f));
            if (scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    }
    if (advance_frame()) retire();
    if (sequence_index_13e == 7) set_crop_rect(field_370, 0.0f, field_374, 256.0f);
    if (sequence_index_13e == 9) set_crop_rect(field_370, 0.0f, field_374, 256.0f);
    return;
}
case 856: {

    if(sequence_index_13e<=5) {
        if(frame_index_140==0) {

            field_370+=params_340[1];
            params_340[1]-=0.5;
            if(params_340[1]<0.3f) params_340[1]=0.3f;
            if(static_cast<double>(time_counter_144)>=params_340[3]) {
                next_sequence_frame();
                packet_80[0] = 0.0f; packet_80[1] = 0.0f; packet_80[2] = 6.0f; packet_80[3] = 0.0f;
                WAVE(25);
                spawn_parented(856,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_80,4);
            }
        }
        if(frame_index_140==1) {
            scale_y_120=scale_x_11c=static_cast<float>((frame_timer_142%3)*0.1f+1.0);
            if(frame_timer_142%5==0) {
                packet_60[0] = 0.0f; packet_60[1] = 0.0f; packet_60[2] = 8.0f; packet_60[3] = 0.0f;
                spawn_parented(856,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_60,4);
            }
            if(frame_timer_142==60) next_sequence_frame();
        }
        if(frame_index_140==2) {
            scale_x_11c*=0.85f;scale_y_120=scale_x_11c;
            if(scale_y_120<=static_cast<double>(0.05f)) RETIRE();
        }
        x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(3*time_counter_144+params_340[0]))*field_370*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(3*time_counter_144+params_340[0]))*field_370+(owner_348->y_f0+100.0));
    }
    if(sequence_index_13e==6 || sequence_index_13e==7) {
        if(related_34c) {

            if(related_34c->frame_index_140<=1) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        }
        if(sequence_index_13e==7 && time_counter_144>5) {
            byte_184=0;state_180=0;scale_y_120*=0.85f;
            if(scale_y_120<=static_cast<double>(0.05f)) RETIRE();
        }
    }
    if(sequence_index_13e==8) {
        if(related_34c) {

            if(related_34c->frame_index_140<=1) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        }
        scale_x_11c+=0.3f;scale_y_120=scale_x_11c;
        if(color_a_113>=20) color_a_113-=20; else RETIRE();
    }
    FINISH();


}
case 855: {
    if(sequence_index_13e==0) {
        x_ec=owner_348->x_ec;y_f0=owner_348->y_f0;
        if(owner_348->action_id_13c!=605 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(sequence_index_13e==1) {
        x_ec=static_cast<float>(61*facing_104+owner_348->x_ec);
        y_f0=static_cast<float>(owner_348->y_f0+232.0);
        if(owner_348->action_id_13c!=605 || owner_348->sequence_index_13e!=1) RETIRE();
    }
    if(owner_348->word_186==0) {FINISH();}
    return;
}
case 857: {
    if(sequence_index_13e==1 || sequence_index_13e==2) {velocity_x_f4=-30.0f;velocity_y_f8=9.99f;}
    if(sequence_index_13e==3) {
        velocity_x_f4=80.0f;velocity_y_f8=0.0f;
        if(y_f0<=150.0f) owner_348->emit_effect(127,x_ec,0.0f,static_cast<unsigned char>(facing_104),1);
        if(time_counter_144%2==0) {

            packet_c8[0]=static_cast<float>(static_cast<float>(mt19937_next_u32()%80u)-40.0);
            packet_c8[1]=static_cast<float>(static_cast<float>(mt19937_next_u32()%15u)+10.0);
            packet_c8[2]=5.0f;
            SPAWN_OWNED(857,static_cast<float>(x_ec-83*facing_104),static_cast<float>(y_f0+77.0),static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)),1,packet_c8,3);
        }
        if(facing_104>0) {
            if(owner_348->x_ec<x_ec && owner_348->sequence_index_13e==2 && owner_348->action_id_13c==607) owner_348->velocity_x_f4=80.0f;
        }
        if(facing_104<0) {
            if(owner_348->x_ec>x_ec && owner_348->sequence_index_13e==2 && owner_348->action_id_13c==607) owner_348->velocity_x_f4=80.0f;
        }
        if(x_ec>2000.0 || x_ec<-720.0f) {retire();owner_348->word_730=1;return;}
    }
    if(sequence_index_13e==4) {
        velocity_x_f4=80.0f;velocity_y_f8=0.0f;
        if(owner_348->sequence_index_13e!=2) RETIRE();
    }
    if(sequence_index_13e==5) {
        params_340[1]-=0.5;
        if(params_340[1]<1.0f) params_340[1]=1.0f;
        motion_004.set_components(params_340[0],params_340[1]);rotation_12c+=12.0;
        scale_x_11c+=0.01f;scale_y_120=scale_x_11c;
        if(color_a_113<=10) RETIRE();color_a_113-=10;
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();
    }
    MOVE();FINISH();
}
case 858: {
    if(state_180==5) RETIRE();
    if(frame_index_140==0 && sequence_index_13e<4) {
        rotation_12c=field_370+rotation_12c;params_340[1]+=1.0;
        motion_004.set_components(params_340[0],params_340[1]);turn_heading(0.0f,0.2f,100.0f);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1000.0 || y_f0<-100.0) RETIRE();
        if(frame_timer_142%2==0) {
            packet_20[0] = rotation_12c; packet_20[1] = 0.0f; packet_20[2] = static_cast<float>(sequence_index_13e); packet_20[3] = 1.0f;
            SPAWN_OWNED(858,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_20,4);
        }
        if(state_180==6) {state_180=0;++byte_184;}
        if(frame_timer_142>240 || state_180!=0) {
            retire();packet_40[0] = rotation_12c; packet_40[1] = 0.0f; packet_40[2] = static_cast<float>(sequence_index_13e); packet_40[3] = 1.0f;
            SPAWN_OWNED(858,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_40,4);
        }
        MOVE();
    }
    if(frame_index_140==1 && sequence_index_13e<4) {
        if(color_a_113<=30) RETIRE();
        scale_x_11c-=0.05f;scale_y_120-=0.05f;color_a_113-=30;
    }
    if(sequence_index_13e==4) {
        if(color_a_113<=40) RETIRE();
        scale_x_11c+=0.1f;scale_y_120+=0.1f;color_a_113-=40;
    }
    FINISH();
}
case 859: {
    if (state_180 == 5) RETIRE();
    switch (sequence_index_13e) {
    case 1:
        advance_six(0);
        advance_phase(0);
        break;
    case 2:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] -= 0.5;
        if (params_340[1] < 0.5f) params_340[1] = 0.5f;
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 = static_cast<float>(velocity_y_f8 * 0.25 + y_f0);
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 3) RETIRE();
        color_a_113 -= 3;
        break;
    case 3:
        scale_x_11c += 0.5;
        scale_y_120 += 0.5;
        if (color_a_113 < 15) RETIRE();
        color_a_113 -= 15;
        color_r_112 -= 15;
        color_g_111 -= 15;
        break;
    case 5:
        advance_six(0);
        if (time_counter_144 % 2 == 0) {
            packet_158[0] = RF(360); packet_158[1] = static_cast<float>(RF(10) + 10.0); packet_158[2] = 9.0f;
            spawn_unparented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_158, 3);
        }
        if (state_180 != 0 && ++word_366 >= 2) {
            byte_184 = 1;
            state_180 = 0;
            word_366 = 0;
        }
        if (y_f0 > 1280.0f) {
            y_f0 = 960.0f;
            x_ec = target_170->x_ec;
            next_sequence_block();
            rotation_12c = params_340[0] = 90.0f;
            motion_004.set_components(params_340[0], params_340[1]);
            return;
        }
        MOVE();
        break;
    case 6: {
        advance_six(0);
        if (state_180 != 0 && ++word_366 >= 2) {
            byte_184 = 1;
            state_180 = 0;
            word_366 = 0;
        }
        if (time_counter_144 % 2 == 0) {
            packet_98[0] = RF(360); packet_98[1] = static_cast<float>(RF(10) + 10.0); packet_98[2] = 9.0f;
            spawn_unparented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_98, 3);
        }
        double cur_y = y_f0;
        if (stage_surface_height() >= cur_y) {
            packet_2a4[0] = 0.0f; packet_2a4[1] = 0.0f;
            emit_effect(127, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1);
            emit_effect(127, x_ec, y_f0, static_cast<unsigned char>(-facing_104), -1);
            packet_2a4[2] = 1.0f;
            SPAWN_OWNED(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2a4, 3);
            packet_2a4[2] = 3.0f;
            SPAWN_OWNED(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2a4, 3);
            owner_348->publish_battle_layout_scalar(20.0f);
            WAVE(40);
            packet_2a4[2] = 2.0f;
            for (float n = 0.0f; n < 20.0f; n += 1.0f) {
                packet_2a4[0] = static_cast<float>(n * 18.0 + static_cast<float>(mt19937_next_u32() % 30));
                packet_2a4[1] = static_cast<float>(static_cast<float>(mt19937_next_u32() % 100) * static_cast<double>(0.1f) + 15.0);
                spawn_unparented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_2a4[0]) > 0.0f), packet_2a4, 3);
            }
            RETIRE();
        }
        MOVE();
        break;
    }
    case 8:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.95f));
        if (params_340[1] < 1.0f) params_340[1] = 1.0f;
        velocity_y_f8 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.2f));
        rotation_12c += field_374;
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 8) RETIRE();
        color_a_113 -= 8;
        MOVE();
        break;
    case 9:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.95f));
        if (params_340[1] < 1.0f) params_340[1] = 1.0f;
        rotation_12c += field_374;
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 8) RETIRE();
        color_a_113 -= 8;
        MOVE();
        break;
    }
    if (advance_frame()) RETIRE();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) RETIRE();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) RETIRE();
    if (sequence_index_13e == 1 && frame_timer_142 == 0 && frame_index_140 == 13) {
        packet_140[0] = 0.0f; packet_140[1] = 0.0f; packet_140[2] = 4.0f;
        spawn_unparented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet_140, 3);
    }
    return;
}
case 861: {
    if(state_180==5) RETIRE();
    if(sequence_index_13e==0) {
        const double old_rotation = rotation_12c;
        rotation_12c = static_cast<float>(field_370 + old_rotation);
        field_370 += 0.1f;
        params_340[1]+=1.0;motion_004.set_components(params_340[0],params_340[1]);
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();
        if(time_counter_144%10==0) {
            packet_70[0] = params_340[0]; packet_70[1] = 0.0f; packet_70[2] = 1.0f; packet_70[3] = 0.0f;
            spawn_parented(861,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_70,4);
        }
        advance_six(0);
        if(state_180!=0 && byte_184<=0) {
            retire();WAVE(21);
            for (count = 0; count < 12; ++count) {
                packet_50[0] = 0.0f; packet_50[1] = 0.0f; packet_50[2] = 2.0f; packet_50[3] = 0.0f;
                spawn_unparented(861,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_50,4);
            }
            return;
        }
        if(state_180!=0) {
            if(state_180==4) byte_184=0;
            state_180=0;
        }
        MOVE();
    }
    if(sequence_index_13e==1) {
        if(related_34c) {
            x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;word_186=related_34c->word_186;
            if(color_a_113<20) RETIRE();scale_x_11c+=0.1f;scale_y_120+=0.1f;color_a_113-=20;
        } else {
            if(color_a_113<=30) RETIRE();scale_x_11c+=0.25;scale_y_120+=0.25;color_a_113-=30;
        }
    }
    if(sequence_index_13e==2) {
        params_340[1]-=0.5;
        if(params_340[1]<0.0f) params_340[1]=0.0f;
        motion_004.set_components(params_340[0],params_340[1]);rotation_12c=field_370+rotation_12c;
        if(color_a_113<=10) RETIRE();scale_x_11c+=0.005f;scale_y_120+=0.005f;color_a_113-=10;MOVE();
    }
    if(sequence_index_13e==3) {
        if(color_a_113<=8) RETIRE();
        scale_x_11c=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(3*time_counter_144))*0.25+scale_x_11c);
        scale_y_120=scale_x_11c;color_a_113-=8;
    }
    if(sequence_index_13e==4) {
        if(!related_34c) RETIRE();word_186=related_34c->word_186;
        rotation_12c-=field_370;field_370+=0.1f;
        if(color_a_113>128) color_a_113-=20;else color_a_113=128;
        x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;
        scale_x_11c=static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(20*time_counter_144))*0.1f+1.2f);
        scale_y_120=scale_x_11c;
    }
    FINISH();
}
case 862: {
    if (state_180 == 5) RETIRE();
    switch (sequence_index_13e) {
    case 0: {
        rotation_12c += field_370;
        velocity_y_f8 -= 0.75;
        double cur_y = y_f0;
        if (stage_surface_height() >= cur_y) {
            packet_b0[0] = static_cast<float>(RF(15) + 10.0); packet_b0[1] = 0.0f; packet_b0[2] = 1.0f;
            spawn_unparented(862, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_b0, 3);
            WAVE(38);
            RETIRE();
        }
        if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
        break;
    }
    case 1: case 2:
        advance_six(0);
        advance_phase(2);
        if (sequence_index_13e == 2 && time_counter_144 >= 2) {
            byte_184 = 0;
            scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.95f));
            goto fade862;
        }
        break;
    case 3: {
        grow_scale(*this);
    }
    fade862:
        if (color_a_113 < 15) RETIRE();
        color_a_113 -= 15;
        color_g_111 -= 15;
        color_r_112 -= 15;
        break;
    case 4:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.95f));
        if (params_340[1] < 1.0f) params_340[1] = 1.0f;
        field_370 += 0.05f;
        velocity_y_f8 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.2f));
        velocity_y_f8 += field_370;
        rotation_12c += field_374;
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 8) RETIRE();
        color_a_113 -= 8;
        color_r_112 -= 8;
        color_g_111 -= 8;
        break;
    }
    MOVE();
    FINISH();
}
case 864: {
    if (state_180 == 5) RETIRE();
    switch (sequence_index_13e) {
    case 0: {
        if (owner_348->word_174 <= 0 || target_170->word_174 <= 0) word_364 = 1;
        rotation_12c += 8.0;
        if (word_374 == 0) {
            MarisaSpawnOwnerView *owner = owner_348;
            MarisaFrameDataView *fd = owner->frame_data_158;
            if (fd->type_a0 == 1) {
                if (abs_float((owner->facing_104 * fd->offset_x_88 + owner->x_ec) - x_ec) <= 100.0 &&
                    abs_float((owner->y_f0 - fd->offset_y_8c) - y_f0) <= 100.0) {
                    word_374 = 20;
                    velocity_x_f4 = static_cast<float>(owner_348->facing_104 * facing_104 * 3);
                    velocity_y_f8 = 6.0f;
                    owner_348->dispatch_event(1);
                    emit_effect(1, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                }
            }
            MarisaSpawnOwnerView *o2 = owner_348;
            MarisaFrameDataView *f2 = o2->frame_data_158;
            if (f2->type_a0 == 2) {
                if (abs_float((o2->facing_104 * f2->offset_x_88 + o2->x_ec) - x_ec) <= 100.0 &&
                    abs_float((o2->y_f0 - f2->offset_y_8c) - y_f0) <= 100.0) {
                    word_374 = 20;
                    velocity_x_f4 = static_cast<float>(owner_348->facing_104 * facing_104 * 5);
                    velocity_y_f8 = 9.0f;
                    owner_348->dispatch_event(2);
                    emit_effect(2, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                }
            }
            MarisaSpawnOwnerView *o3 = owner_348;
            MarisaFrameDataView *f3 = o3->frame_data_158;
            if (f3->type_a0 == 3) {
                if (abs_float((o3->facing_104 * f3->offset_x_88 + o3->x_ec) - x_ec) <= 100.0 &&
                    abs_float((o3->y_f0 - f3->offset_y_8c) - y_f0) <= 100.0) {
                    word_374 = 20;
                    velocity_x_f4 = static_cast<float>(owner_348->facing_104 * facing_104 * 8);
                    velocity_y_f8 = 12.0f;
                    owner_348->dispatch_event(3);
                    emit_effect(3, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                }
            }
        } else {
            if (--word_374 < 0) word_374 = 0;
        }
        double cur_y = y_f0;
        if (stage_surface_height() < cur_y) {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - static_cast<double>(0.35f));
        } else {
            if (velocity_x_f4 > 0.0f) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 - static_cast<double>(0.1f));
                if (velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
            }
            if (velocity_x_f4 < 0.0f) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 + static_cast<double>(0.1f));
                if (velocity_x_f4 > 0.0f) velocity_x_f4 = 0.0f;
            }
        }
        if (velocity_y_f8 < 0.0f) {
            double y2 = y_f0;
            if (stage_surface_height() > y2) {
                if (velocity_y_f8 > -2.0f) {
                    WAVE(37);
                    velocity_y_f8 = 0.0f;
                } else {
                    WAVE(37);
                    velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(0.85f));
                    velocity_y_f8 = static_cast<float>(velocity_y_f8 * static_cast<double>(-0.8f));
                }
            }
        }
        if (facing_104 > 0) {
            if (x_ec > 1280.0f && velocity_x_f4 > 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
            if (x_ec < 0.0f && velocity_x_f4 < 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
        }
        if (facing_104 < 0) {
            if (x_ec > 1280.0f && velocity_x_f4 < 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
            if (x_ec < 0.0f && velocity_x_f4 > 0.0f) { WAVE(37); velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(-0.8f)); }
        }
        if (time_counter_144 >= 120) {
            if (blend_mode_114 == 0) blend_mode_114 = 3;
            add_r_11a = static_cast<unsigned char>((time_counter_144 - 120) * 4);
            if (time_counter_144 >= 184) add_r_11a = 255;
            add_b_118 = add_r_11a;
            add_g_119 = add_r_11a;
        }
        if (time_counter_144 >= 180) {
            double y3 = y_f0;
            if (stage_surface_height() >= y3) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                packet_2d4[0] = 0.0f; packet_2d4[1] = 0.0f; packet_2d4[2] = 4.0f;
                emit_effect(127, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1);
                emit_effect(127, x_ec, y_f0, static_cast<unsigned char>(-facing_104), -1);
                packet_2d4[2] = 1.0f;
                SPAWN_OWNED(864, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2d4, 3);
                packet_2d4[2] = 3.0f;
                SPAWN_OWNED(864, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_2d4, 3);
                owner_348->publish_battle_layout_scalar(20.0f);
                WAVE(40);
                packet_2d4[2] = 2.0f;
                for (float n = 0.0f; n < 20.0f; n += 1.0f) {
                    packet_2d4[0] = static_cast<float>(n * 18.0 + static_cast<float>(mt19937_next_u32() % 30));
                    packet_2d4[1] = static_cast<float>(static_cast<float>(mt19937_next_u32() % 100) * static_cast<double>(0.1f) + 15.0);
                    spawn_unparented(864, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1 - 2 * (lookup_orientation_sine_quantized_abs(-packet_2d4[0]) > 0.0f), packet_2d4, 3);
                }
                RETIRE();
            }
        }
        MOVE();
        break;
    }
    case 1:
        advance_six(0);
        advance_phase(0);
        break;
    case 2:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] -= 0.5;
        if (params_340[1] < 0.5f) params_340[1] = 0.5f;
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 = static_cast<float>(velocity_y_f8 * 0.25 + y_f0);
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 3) RETIRE();
        color_a_113 -= 3;
        break;
    case 3:
        scale_x_11c += 0.5;
        scale_y_120 += 0.5;
        if (color_a_113 < 15) RETIRE();
        color_a_113 -= 15;
        color_r_112 -= 15;
        color_g_111 -= 15;
        break;
    }
    if (advance_frame()) RETIRE();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) RETIRE();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) RETIRE();
    if (sequence_index_13e == 1 && frame_timer_142 == 0 && frame_index_140 == 13) {
        packet_128[0] = 0.0f; packet_128[1] = 0.0f; packet_128[2] = 4.0f;
        spawn_unparented(864, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet_128, 3);
    }
    return;
}
case 865: {
    switch(sequence_index_13e) {
    case 0:case 1:case 2:case 3:case 4:case 5: {
        if(owner_348->word_7a4==0) {word_364=0;word_366=0;word_368=0;byte_184=0;state_180=0;}
        if(owner_348->word_174<=0 || target_170->word_174<=0 || owner_348->word_7a6<=0) {
            packet_230[0] = 0.0f; packet_230[1] = 0.0f; packet_230[2] = 6.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_230,3);

            packet_230[2]=7.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_230,3);
            RETIRE();
        }
        if(owner_348->word_7a4==sequence_index_13e+2) {
            owner_348->word_7a4=1;WAVE(0);

            packet_2bc[0]=-atan2_degrees(target_170->y_f0-owner_348->y_f0,static_cast<float>((target_170->x_ec-owner_348->x_ec)*owner_348->facing_104));
            if(packet_2bc[0]>30.0) packet_2bc[0]=30.0f;if(packet_2bc[0]<-30.0) packet_2bc[0]=-30.0f;
            packet_2bc[1]=15.0f;packet_2bc[2]=8.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_2bc,3);

            packet_2bc[2]=9.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_2bc,3);

            packet_2bc[2]=10.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_2bc,3);
        }
        if(owner_348->word_7a4==8 && word_364==0) {
            word_364=1;if(sequence_index_13e==0) WAVE(4);
            packet_248[0] = 0.0f; packet_248[1] = 0.0f; packet_248[2] = 19.0f;
            spawn_parented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_248,3);

            packet_248[2]=21.0f;
            spawn_parented(865,x_ec,y_f0,static_cast<unsigned char>(owner_348->facing_104),1,packet_248,3);
        }
        if(owner_348->word_7a4==50) {
            packet_26c[0] = 0.0f; packet_26c[1] = 0.0f; packet_26c[2] = 23.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(facing_104),-1,packet_26c,3);
            if(R(100) >= 90) {
                packet_26c[0]=0.0f;packet_26c[1]=0.0f;packet_26c[2]=24.0f;
                spawn_unparented(865,static_cast<float>(RF(50)+x_ec-25.0),static_cast<float>(RF(50)+y_f0-25.0),static_cast<unsigned char>(facing_104),1,packet_26c,3);
            }
            if(word_366==0) {state_180=0;byte_184=1;word_366=1;}
            if(state_180!=0 && ++word_368 >= 11) {word_368=0;state_180=0;byte_184=1;}
        }
        if(owner_348->word_7a4==50) {
            params_340[1]+=0.25;
            if(params_340[1]>180.0f) params_340[1]=180.0f;
            x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]-owner_348->field_7ac)*params_340[1]*facing_104+owner_348->field_8a0);
            y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]-owner_348->field_7ac)*params_340[1]+owner_348->field_8a4);
        } else {
            if(params_340[1]<=120.0) {
                params_340[1]+=5.0;
                if(params_340[1]>120.0) params_340[1]=120.0f;
            } else {
                params_340[1]-=0.5;
                if(params_340[1]<120.0) params_340[1]=120.0f;
            }
            x_ec=static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]-owner_348->field_7ac)*params_340[1]*facing_104+owner_348->x_ec);
            y_f0=static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]-owner_348->field_7ac)*params_340[1]+(owner_348->y_f0+100.0));
        }
        break;
    }
    case 6:case 9:
        scale_x_11c*=0.9f;scale_y_120=scale_x_11c;
        if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();break;
    case 7:case 10:
        scale_x_11c+=0.2f;scale_y_120=scale_x_11c;
        if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();break;
    case 8: {
        advance_six(5);if(emit_repeated(0,0,3)) RETIRE();
        if(byte_184<=0) {
            packet_23c[0] = 0.0f; packet_23c[1] = 0.0f; packet_23c[2] = 9.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_23c,3);
            packet_23c[2]=10.0f;
            spawn_unparented(865,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_23c,3);RETIRE();
        }
        params_340[1]+=0.1f;motion_004.set_components(params_340[0],params_340[1]);MOVE();
        if(x_ec>1380.0f || x_ec<-100.0 || y_f0>1060.0f || y_f0<-100.0) RETIRE();break;
    }
    case 19:case 20:
        if(owner_348->word_7a4==50) word_364=1;
        if(related_34c) {
            x_ec=static_cast<float>(50*facing_104+related_34c->x_ec);y_f0=related_34c->y_f0;
            rotation_12c=static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->params_340[0]-owner_348->field_7ac)*(-4.0));
        } else {word_364=1;byte_184=0;}
        if(word_364==0) {
            if(owner_348->word_7a8<=0) {word_364=1;byte_184=0;return;}
            scale_y_120+=0.1f;if(scale_y_120>1.0f) scale_y_120=1.0f;advance_six(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        } else {
            byte_184=0;scale_y_120*=0.9f;
            if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        }
        break;
    case 21:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;} else word_364=1;
        if(word_364==0) {
            scale_x_11c=static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(static_cast<double>(time_counter_144)*3.0))*0.2f+1.0);
            scale_y_120=scale_x_11c;
            if(color_a_113<=245) color_a_113+=10;else color_a_113=255;
            if(owner_348->word_7a8<=0) {word_364=1;byte_184=0;return;}
        } else {
            scale_y_120*=0.98f;if(color_a_113>10) {color_a_113-=10;color_r_112-=10;color_g_111-=10;} else RETIRE();
        }
        break;
    case 22:
        owner_348->byte_8a8 = 1;
        if (owner_348->word_174 <= 0 || target_170->word_174 <= 0 || owner_348->word_7a6 <= 0) {
            owner_348->byte_8a8 = 0;
            RETIRE();
        }
        if (word_364 == 0) {
            params_340[1] -= 0.15f;
            if (params_340[1] <= 0.0f) {
                params_340[1] = 0.0f;
                if (++word_366 >= 45) word_364 = 1;
            }
        } else {
            params_340[1] += 0.2f;
            params_340[0] = -atan2_degrees(static_cast<float>((owner_348->y_f0 + 100.0) - y_f0), static_cast<float>(facing_104 * (owner_348->x_ec - x_ec)));
            double dy = (owner_348->y_f0 + 100.0) - y_f0;
            if (dy * dy + (owner_348->x_ec - x_ec) * (owner_348->x_ec - x_ec) <= params_340[1] * params_340[1]) {
                owner_348->byte_8a8 = 0;
                owner_348->word_7a4 = 0;
                RETIRE();
            }
        }
        motion_004.set_components(params_340[0], params_340[1]);
        MOVE();
        owner_348->field_8a0 = x_ec;
        owner_348->field_8a4 = y_f0;
        break;
    case 23:
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
        if (color_a_113 < 25) RETIRE();
        color_a_113 -= 25;
        color_r_112 -= 25;
        color_g_111 -= 25;
        break;
    case 24:
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.99f));
        if (color_a_113 < 5) RETIRE();
        color_a_113 -= 5;
        color_r_112 -= 5;
        color_g_111 -= 5;
        velocity_y_f8 -= 0.1f;
        y_f0 += velocity_y_f8;
        break;
    }
    FINISH();
}
case 869: {

    switch(sequence_index_13e) {
    case 1:case 3:case 5:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}else word_364=2;
        if(word_364==0) {

            if(owner_348->action_id_13c!=619) {word_364=2;return;}
            if(owner_348->sequence_index_13e>=5) {word_364=2;return;}
            advance_six(0);advance_phase(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        }
        if(word_364==2) {
            byte_184=0;scale_y_120*=0.99f;scale_x_11c+=0.2f;
            if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        break;
    case 2:case 4:case 6:
        scale_y_120+=0.2f;scale_x_11c+=0.05f;if(color_a_113>5) color_a_113-=5; else RETIRE();break;
    case 7: {
        if(word_364!=0) {if(color_a_113>10) color_a_113-=10; else RETIRE();break;}
        if(time_counter_144%2==0) {
            packet_d4[0]=RF(360);packet_d4[1]=static_cast<float>(RF(70)*static_cast<double>(0.1f)+10.0);packet_d4[2]=12.0f;
            spawn_unparented(869,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_d4,3);
        }

        if(owner_348->action_id_13c==619) {
            x_ec=static_cast<float>(100*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+105.0);
            if(owner_348->action_id_13c==619 && owner_348->sequence_index_13e>=5) word_364=1;
        } else word_364=1;
        break;
    }
    case 9: {
        if(word_364==0) {
            field_370 = static_cast<float>(static_cast<double>(params_340[1]) + field_370);params_340[1]*=0.95f;
            scale_x_11c+=params_340[3];scale_y_120=scale_x_11c;params_340[3]*=0.8f;
            if(owner_348->action_id_13c==619 && owner_348->sequence_index_13e==4) {params_340[3]=0.75f;params_340[1]=7.0f;word_364=1;}
            if(owner_348->action_id_13c!=619) {word_364=2;return;}
        }
        if(word_364==1) {
            field_370 = static_cast<float>(static_cast<double>(params_340[1]) + field_370);params_340[1]*=0.9f;
            scale_x_11c=params_340[3]+scale_x_11c;scale_y_120=scale_x_11c;params_340[3]=0.95f*params_340[3];
            if(color_a_113>5) color_a_113-=5; else RETIRE();
        }
        if(!related_34c) {word_364=2;return;}
        double cosine=lookup_orientation_cosine_quantized_abs(-params_340[0]);
        x_ec=static_cast<float>(cosine*field_370*facing_104+related_34c->x_ec);
        double sine=lookup_orientation_sine_quantized_abs(-params_340[0]);
        y_f0=static_cast<float>(sine*field_370+related_34c->y_f0);
        if(word_364==2) {if(color_a_113>10) color_a_113-=10; else RETIRE();}break;
    }
    case 10:
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;}
        if(word_364==0) {
            if(owner_348->action_id_13c!=619) {word_364=2;return;}
            if(scale_y_120<static_cast<double>(0.1f)) scale_y_120+=0.005f;
            else {scale_y_120=0.1f;byte_184=1;word_364=1;}
        }
        if(word_364==1) {
            if(owner_348->action_id_13c!=619) {word_364=2;return;}
            if(owner_348->sequence_index_13e==4) {
                packet_20c[0]=rotation_12c;select_sequence(5);packet_20c[1]=0.0f;packet_20c[2]=6.0f;
                scale_x_11c=4.0f;scale_y_120=2.0f;word_364=0;word_366=0;
                spawn_unparented(869,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_20c,3);WAVE(11);byte_184=1;state_180=0;return;
            }
            advance_six(0);advance_phase(0);
            if(state_180!=0 && ++word_366>=5) {word_366=0;byte_184=1;state_180=0;}
        }
        if(word_364==2) {
            byte_184=0;scale_y_120*=0.99f;scale_x_11c+=0.2f;
            if (color_a_113 > 5) {
                color_a_113 -= 5;
                FINISH();
            }
            RETIRE();
        }
        break;
    case 11: {
        if(word_364!=0) {if(color_a_113>10) color_a_113-=10; else RETIRE();break;}
        if(time_counter_144%2==0) {
            packet_1f4[0]=RF(360);packet_1f4[1]=static_cast<float>(RF(30)*static_cast<double>(0.1f)+2.0);packet_1f4[2]=12.0f;
            spawn_unparented(869,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_1f4,3);
        }

        if(owner_348->action_id_13c==619) {
            x_ec=static_cast<float>(100*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+105.0);
            if(owner_348->action_id_13c==619 && owner_348->sequence_index_13e==4) {select_sequence(7);return;}
        }
        if(owner_348->action_id_13c!=619) {word_364=1;return;}
        break;
    }
    case 12:
        motion_004.set_components(params_340[0],params_340[1]);params_340[1]*=0.95f;scale_x_11c*=0.98f;scale_y_120=scale_x_11c;
        if(time_counter_144>=10) {if(color_a_113<10) RETIRE();color_a_113-=10;}MOVE();break;
    }
    FINISH();


}
case 900: {
    switch (sequence_index_13e) {
    case 0: case 1: case 2: case 3: {
        if (owner_348->check_469ef0()) RETIRE();
        advance_six(20);
        rotation_12c += field_378;
        if (word_364 == 0) {
            if (owner_348->action_id_13c == 710) {
                if (owner_348->sequence_index_13e <= 2) {
                    params_340[0] += params_340[3];
                    params_340[1] += 1.0;
                    x_ec = static_cast<float>(
                        facing_104 * (owner_348->frame_data_158->offset_x_98 + params_340[1] * lookup_orientation_cosine_quantized_abs(-params_340[0]))
                        + owner_348->x_ec);
                    y_f0 = static_cast<float>(
                        (owner_348->y_f0 - owner_348->frame_data_158->offset_y_9c)
                        + lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1]);
                }
                if (owner_348->sequence_index_13e == 3) {
                    byte_184 = 1;
                    state_180 = 0;
                    word_364 = 1;
                    params_340[1] = static_cast<float>(lookup_orientation_tangent(params_340[3]) * params_340[1]);
                    params_340[0] += 90.0;
                }
            }
            if (state_180 == 6) {
                packet_1dc[0] = 0.0f; packet_1dc[1] = 0.0f; packet_1dc[2] = 12.0f;
                spawn_unparented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_1dc, 3);
                RETIRE();
            }
        } else {
            if (state_180 != 0) {
                packet_1c4[0] = 0.0f; packet_1c4[1] = 0.0f; packet_1c4[2] = 12.0f;
                spawn_unparented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_1c4, 3);
                RETIRE();
            }
            motion_004.set_components(params_340[0], params_340[1]);
            if (time_counter_144 % 20 == 0) {

                packet_1ac[0] = static_cast<float>(params_340[0] + 150.0 + RF(60));
                packet_1ac[1] = static_cast<float>(RF(9) + 6.0);
                packet_1ac[2] = static_cast<float>(sequence_index_13e + 14.0);
                spawn_unparented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_1ac, 3);
            }
            MOVE();
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) RETIRE();
        }
        break;
    }
    case 4: case 5: case 6: case 7:
        scale_x_11c *= 0.9f; scale_y_120 = scale_x_11c;
        if (color_a_113 > 15) color_a_113 -= 15; else RETIRE();
        break;
    case 8: case 9: case 10: case 11:
        if (!related_34c) RETIRE();
        x_ec = related_34c->x_ec; y_f0 = related_34c->y_f0;
        scale_x_11c += 0.05f; scale_y_120 = scale_x_11c;
        if (color_a_113 > 10) color_a_113 -= 10; else RETIRE();
        break;
    case 12:
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
        if (color_a_113 < 20) RETIRE();
        color_a_113 -= 20;
        color_r_112 -= 20;
        color_g_111 -= 20;
        break;
    case 13:
        scale_x_11c += 0.2f; scale_y_120 = scale_x_11c;
        if (color_a_113 > 10) color_a_113 -= 10; else RETIRE();
        break;
    case 14: case 15: case 16: case 17:
        if (color_a_113 <= 10) RETIRE();
        color_a_113 -= 10;
        motion_004.set_components(params_340[0], params_340[1]);
        MOVE();
        break;
    case 18:
        if (owner_348->word_174 <= 0 || byte_184 <= 0) {
            packet_17c[0] = 0.0f; packet_17c[1] = 0.0f; packet_17c[2] = 4.0f;
            spawn_parented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_17c, 3);
            RETIRE();
        }
        if (time_counter_144 % 20 == 0) {
            packet_194[0] = 0.0f; packet_194[1] = 0.0f; packet_194[2] = 10.0f;
            spawn_parented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_194, 3);
        }
        rotation_12c += 2.0;
        motion_004.set_components(params_340[0], params_340[1]);
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) RETIRE();
        MOVE();
        break;
    }
    FINISH();
}
case 910: {
    switch (sequence_index_13e) {
    case 0: {
        if (owner_348->check_469ef0()) RETIRE();
        advance_six(20);
        if (state_180 != 0) {
            packet_28c[0] = 0.0f; packet_28c[1] = 0.5f; packet_28c[2] = 3.0f;
            spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_28c, 3);

            packet_28c[2] = 9.0f;
            spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_28c, 3);
            for (int n = 0; n < 5; ++n) {
                packet_28c[0] = RF(360); packet_28c[1] = static_cast<float>(RF(10) + 10.0); packet_28c[2] = 1.0f;
                spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_28c, 3);
            }
            RETIRE();
        }
        if (time_counter_144 % 5 == 0) {
            packet_164[0] = static_cast<float>(150.0 - atan2_degrees(velocity_y_f8, velocity_x_f4) + RF(60)); packet_164[1] = static_cast<float>(RF(12) + 8.0); packet_164[2] = 1.0f;
            spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_164, 3);
        }
        int max_b, min_b;
        switch (g_match_identifier) {
        case 3: max_b = 4; min_b = 1; break;
        case 2: max_b = 3; min_b = 1; break;
        case 1: max_b = 2; min_b = 1; break;
        case 0: max_b = 1; min_b = 0; break;
        }
        if (word_364 < max_b) {
            if (facing_104 * velocity_x_f4 > 0.0f && x_ec > 1280.0f) { velocity_x_f4 = -velocity_x_f4; ++word_364; }
            if (facing_104 * velocity_x_f4 < 0.0f && x_ec < 0.0f) { velocity_x_f4 = -velocity_x_f4; ++word_364; }
            if (velocity_y_f8 > 0.0f && y_f0 > 900.0) { velocity_y_f8 = -velocity_y_f8; ++word_364; }
        }
        if (velocity_y_f8 < 0.0f) {
            double cur_y = y_f0;
            if (stage_surface_height() > cur_y) {
                if (word_364 >= min_b) {
                    WAVE(13);
                    packet_304[0] = 0.0f; packet_304[1] = 0.0f;
                    packet_304[2] = 5.0f;
                    switch (g_match_identifier) {
                    case 3: packet_304[2] = 7.0f; break;
                    case 2: packet_304[2] = 6.0f; break;
                    case 1: packet_304[2] = 5.0f; break;
                    case 0: packet_304[2] = 5.0f; break;
                    }
                    publish_battle_layout_scalar(10.0f);
                    spawn_unparented(910, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, packet_304, 3);

                    packet_304[1] = 0.5f;
                    packet_304[2] = 4.0f;
                    spawn_unparented(910, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, packet_304, 3);
                    for (int n = 0; n < 7; ++n) {
                        packet_304[0] = RF(360); packet_304[1] = static_cast<float>(RF(10) + 15.0); packet_304[2] = 2.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_304, 3);
                    }
                    RETIRE();
                }
                if (word_364 < max_b) { velocity_y_f8 = -velocity_y_f8; ++word_364; }
            }
        }
        rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 > 1300.0f || y_f0 < -500.0) RETIRE();
        break;
    }
    case 1:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.95f));
        if (params_340[1] < 1.0f) params_340[1] = 1.0f;
        field_370 += 0.05f;
        velocity_y_f8 += field_370;
        rotation_12c += field_374;
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 8) RETIRE();
        color_a_113 -= 8;
        color_r_112 -= 8;
        color_g_111 -= 8;
        break;
    case 2:
        motion_004.set_components(params_340[0], params_340[1]);
        params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.95f));
        if (params_340[1] < 1.0f) params_340[1] = 1.0f;
        field_370 += 0.05f;
        velocity_y_f8 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.2f));
        velocity_y_f8 += field_370;
        rotation_12c += field_374;
        scale_x_11c += 0.01f;
        scale_y_120 += 0.01f;
        if (color_a_113 < 8) RETIRE();
        color_a_113 -= 8;
        color_r_112 -= 8;
        color_g_111 -= 8;
        break;
    case 3: case 4: {
        grow_scale(*this);
        if (color_a_113 < 15) RETIRE();
        color_a_113 -= 15;
        color_g_111 -= 15;
        color_r_112 -= 15;
        break;
    }
    case 5:
        advance_six(0);
        advance_phase(0);
        if (owner_348->check_469ef0()) byte_184 = 0;
        if (time_counter_144 < 16 && byte_184 != 0) break;
        byte_184 = 0;
    case 9:
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.95f));
        if (color_a_113 >= 10) {
            color_a_113 -= 10;
            color_r_112 -= 10;
            color_g_111 -= 10;
            break;
        }
        RETIRE();
    case 6:
        advance_six(0);
        advance_phase(0);
        if (owner_348->check_469ef0()) byte_184 = 0;
        break;
    case 7:
        advance_six(0);
        advance_phase(0);
        if (owner_348->check_469ef0()) {
            byte_184 = 0;
            next_sequence_block();
            return;
        }
        break;
    case 8:
        byte_184 = 0;
        scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.92f));
        if (color_a_113 < 15) RETIRE();
        color_a_113 -= 15;
        color_r_112 -= 15;
        color_g_111 -= 15;
        break;
    }
    MOVE();
    if (advance_frame()) retire();
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 7) retire();
    return;
}
case 920: {
    switch (sequence_index_13e) {
    case 1:
        rotation_12c += 2.0;
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.92f));
        if (color_a_113 < 15) RETIRE();
        color_a_113 -= 15;
        color_r_112 -= 15;
        color_g_111 -= 15;
        motion_004.set_components(params_340[0], params_340[1]);
        MOVE();
        break;
    case 2:
        rotation_12c += 2.0;
        if (word_364 == 0) {
            if (state_180 != 0 || time_counter_144 >= static_cast<int>(params_340[3]) || owner_348->check_469ef0()) {
                word_364 = 1;
                byte_184 = 0;
                return;
            }
            params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.98f));
            if (params_340[1] < 1.0f) params_340[1] = 1.0f;
        } else {
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.92f));
            if (color_a_113 < 20) RETIRE();
            color_a_113 -= 20;
            color_r_112 -= 20;
            color_g_111 -= 20;
        }
        motion_004.set_components(params_340[0], params_340[1]);
        MOVE();
        break;
    case 3:
        if (related_34c) {
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            rotation_12c = related_34c->rotation_12c;
        }
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.3f));
        if (color_a_113 < 20) RETIRE();
        color_a_113 -= 20;
        break;
    case 4:
        if (time_counter_144 % 8 != 0) {
            packet_14c[0] = 0.0f; packet_14c[1] = 0.0f; packet_14c[2] = 5.0f;
            spawn_parented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_14c, 3);
        }
        if (owner_348->action_id_13c > 730 || owner_348->action_id_13c < 732) RETIRE();
        if (owner_348->action_id_13c == 730 || owner_348->action_id_13c == 731) {
            if (owner_348->sequence_index_13e >= 4) RETIRE();
            x_ec = static_cast<float>(owner_348->facing_104 * owner_348->frame_data_158->offset_x_98 + owner_348->x_ec);
            y_f0 = static_cast<float>(owner_348->y_f0 - owner_348->frame_data_158->offset_y_9c);
        }
        scale_y_120 = scale_x_11c = static_cast<float>((time_counter_144 % 2) * static_cast<double>(0.2f) + 0.9f);
        break;
    case 5:
        if (related_34c) {
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
        }
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.4f));
        if (color_a_113 < 30) RETIRE();
        color_a_113 -= 30;
        break;
    case 6:
        if (word_364 == 0) {
            if (color_a_113 <= 205) color_a_113 += 50;
            else { color_a_113 = 255; word_364 = 1; }
        } else {
            if (color_a_113 < 10) RETIRE();
            color_a_113 -= 10;
            color_b_110 -= 10;
            color_r_112 -= 10;
        }
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.02f));
        break;
    case 9:
        rotation_12c = RF(360);
        if (owner_348->check_469ef0()) RETIRE();
        if (related_34c) {
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (related_34c->word_364 != 0) {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            } else {
                if (time_counter_144 % 6 == 0) {
                    packet_134[0] = 0.0f; packet_134[1] = 0.0f; packet_134[2] = 3.0f;
                    spawn_parented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_134, 3);
                }
            }
        } else {
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.85f));
            if (scale_x_11c < 0.01f) RETIRE();
        }
        break;
    case 10:
        field_370 -= 20.0;
        field_374 += params_340[1];
        if (field_374 > 1380.0f) field_374 = 1380.0f;
        if (word_364 == 0) {
            params_340[1] += 3.0;
            publish_bounds(0, static_cast<int>(scale_y_120 * 35.0), static_cast<int>(field_374), static_cast<int>(scale_y_120 * -35.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
            advance_six(0);
            if (state_180 != 0 && ++word_366 >= 3) {
                state_180 = 0;
                word_366 = 0;
            }
            advance_phase(0);
            advance_six(0);
            int interval;
            float lifetime;
            switch (g_match_identifier) {
            case 3: interval = 2; lifetime = 120.0f; break;
            case 2: interval = 3; lifetime = 60.0f; break;
            case 1: interval = 6; lifetime = 30.0f; break;
            case 0: interval = 0; lifetime = 0.0f; break;
            }
            if (interval != 0 && time_counter_144 % interval == 0) {
                packet_30[0] = static_cast<float>(RF(40) - 20.0); packet_30[1] = static_cast<float>(RF(9) + 6.0); packet_30[2] = 2.0f; packet_30[3] = lifetime;
                spawn_unparented(920, static_cast<float>(facing_104 * RF(static_cast<unsigned>(field_374)) + x_ec), static_cast<float>((y_f0 + 10.0) - RF(20)), static_cast<unsigned char>(facing_104), 1, packet_30, 4);
            }
            if (owner_348->action_id_13c < 730 || owner_348->action_id_13c > 732) RETIRE();
            if (owner_348->action_id_13c == 730 || owner_348->action_id_13c == 731) {
                if (owner_348->sequence_index_13e >= 4) {
                    word_364 = 1;
                } else {
                    x_ec = static_cast<float>(owner_348->facing_104 * owner_348->frame_data_158->offset_x_98 + owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0 - owner_348->frame_data_158->offset_y_9c);
                }
            }
            if (owner_348->check_469ef0()) RETIRE();
        } else {
            params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.8f));
            byte_184 = 0;
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.85f));
            if (scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    case 11: {
        rotation_12c = RF(360);
        if (!related_34c) RETIRE();
        float len = related_34c->field_374;
        x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-related_34c->rotation_12c) * len * related_34c->facing_104 + related_34c->x_ec);
        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-related_34c->rotation_12c) * len + related_34c->y_f0);
        if (related_34c->word_364 != 0) {
            scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.8f));
            if (scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    }
    case 12:
        field_370 -= 20.0;
        field_374 += params_340[1];
        if (word_364 == 0) {
            rotation_12c = params_340[0] = owner_348->rotation_12c;
            rotation_12c = params_340[0];
            float dx = static_cast<float>(lookup_orientation_tangent(static_cast<float>(90.0 - params_340[0])) * y_f0);
            const double height = y_f0;
            field_378 = sqrt_float_value(static_cast<float>(dx * dx + height * height));
            if (field_374 > field_378) field_374 = field_378;
            params_340[1] += 3.0;
            publish_bounds(0, static_cast<int>(scale_y_120 * 35.0), static_cast<int>(field_374), static_cast<int>(scale_y_120 * -35.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
            advance_six(0);
            if (state_180 != 0 && ++word_366 >= 3) {
                state_180 = 0;
                word_366 = 0;
            }
            advance_phase(0);
            advance_six(0);
            if (time_counter_144 % 2 == 0) {
                packet_11c[0] = static_cast<float>((RF(120) - 60.0) + params_340[0]); packet_11c[1] = static_cast<float>(RF(5) + 10.0); packet_11c[2] = 1.0f;
                spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet_11c, 3);
            }
            int interval;
            float lifetime;
            switch (g_match_identifier) {
            case 3: interval = 2; lifetime = 300.0f; break;
            case 2: interval = 3; lifetime = 240.0f; break;
            case 1: interval = 6; lifetime = 180.0f; break;
            case 0: interval = 0; lifetime = 0.0f; break;
            }
            if (lookup_orientation_cosine_quantized_abs(-params_340[0]) * field_374 * facing_104 + x_ec < 1380.0 &&
                lookup_orientation_cosine_quantized_abs(-params_340[0]) * field_374 * facing_104 + x_ec > -100.0 &&
                lookup_orientation_sine_quantized_abs(-params_340[0]) * field_374 + y_f0 <= 20.0) {
                if (interval != 0 && time_counter_144 % interval == 0) {
                    packet_10[0] = static_cast<float>(-RF(80) - 40.0); packet_10[1] = static_cast<float>(RF(22) + 3.0); packet_10[2] = 2.0f; packet_10[3] = lifetime;
                    spawn_unparented(920,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * field_374 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * field_374 + y_f0),
                        static_cast<unsigned char>(facing_104), 1, packet_10, 4);
                }
                if (time_counter_144 % 3 == 0) {
                    packet_104[0] = 0.0f; packet_104[1] = 0.0f; packet_104[2] = 6.0f;
                    spawn_unparented(920,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * field_374 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * field_374 + y_f0),
                        static_cast<unsigned char>(facing_104), -1, packet_104, 3);
                }
            }
            if (owner_348->action_id_13c != 733) RETIRE();
            if (owner_348->sequence_index_13e >= 6) {
                word_364 = 1;
            } else {
                x_ec = static_cast<float>(owner_348->facing_104 * (lookup_orientation_cosine_quantized_abs(-params_340[0]) * 200.0 + owner_348->frame_data_158->offset_x_98) + owner_348->x_ec);
                y_f0 = static_cast<float>((owner_348->y_f0 - owner_348->frame_data_158->offset_y_9c) + lookup_orientation_sine_quantized_abs(-params_340[0]) * 200.0);
            }
            if (owner_348->check_469ef0()) RETIRE();
        } else {
            params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.8f));
            byte_184 = 0;
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.85f));
            if (scale_y_120 <= 0.01f) RETIRE();
        }
        break;
    }
    if (advance_frame()) retire();
    if (sequence_index_13e == 10 || sequence_index_13e == 12) set_crop_rect(field_370, 0.0f, field_374, 256.0f);
    return;
}
case 970: {
    switch (sequence_index_13e) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        params_340[1] = static_cast<float>(params_340[1] * static_cast<double>(0.95f));
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
        rotation_12c += field_370;
        if (owner_348->check_469ef0()) word_364 = 2;
        if (word_364 == 0) {
            if (color_a_113 <= 240) color_a_113 += 15;
            else { color_a_113 = 255; word_364 = 1; }
            x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + field_374);
            y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + field_378);
        }
        if (word_364 == 1) {
            ++word_366;
            x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + field_374);
            y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + field_378);
            word_364 = 2;
        }
        if (word_364 == 2) {
            x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + field_374);
            y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + field_378);
            if (color_a_113 > 5) {
                color_a_113 -= 5;
                FINISH();
            }
            RETIRE();
        }
        break;
    }
    FINISH();
}
case 980: {

    update_ping_pong_motion();FINISH();

}
case 989: {
 {
    if(owner_348->action_id_13c<300) RETIRE();if(owner_348->word_186>0) return;
    if(sequence_index_13e==0) {
        x_ec=static_cast<float>(static_cast<float>(facing_104)*params_340[0]+owner_348->x_ec);y_f0=owner_348->y_f0+params_340[1];
        scale_x_11c+=0.001f;scale_y_120+=0.001f;
        if(color_b_110<250) color_b_110+=5; else {color_b_110=255;color_g_111+=4;}
        if(time_counter_144>=120) {
            select_sequence(2);packet_ec[0] = 0.0f; packet_ec[1] = 0.0f; packet_ec[2] = 3.0f;spawn_parented(989,x_ec,y_f0,static_cast<unsigned char>(facing_104),1,packet_ec,3);
            color_b_110=255;color_g_111=255;color_r_112=255;return;
        }
    }
    if(sequence_index_13e==1) {
        if(color_a_113<250) color_a_113+=5; else color_a_113=255;
        scale_x_11c-=0.002f;scale_y_120-=0.002f;
        if(related_34c) {x_ec=related_34c->x_ec;y_f0=related_34c->y_f0;if(related_34c->sequence_index_13e==2) RETIRE();}
    }
    if(sequence_index_13e==2) {
        if(color_a_113<10) RETIRE();scale_x_11c*=0.9f;scale_y_120=scale_x_11c;color_a_113-=10;color_g_111-=10;color_r_112-=10;
    }
    if(sequence_index_13e==3) {
        if(color_a_113<5) RETIRE();scale_x_11c+=0.1f;scale_y_120+=0.1f;color_a_113-=5;color_g_111-=5;color_r_112-=5;
    }
    FINISH();
}

}
case 990: {
 {
    x_ec=static_cast<float>(owner_348->x_ec-82*facing_104);y_f0=static_cast<float>(owner_348->y_f0+132.0);
    if((owner_348->action_id_13c==600 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==601 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==602 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==619 && owner_348->sequence_index_13e==4)
       || (owner_348->action_id_13c==619 && owner_348->sequence_index_13e==5)
       || (owner_348->action_id_13c==731 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==731 && owner_348->sequence_index_13e==2)
       || (owner_348->action_id_13c==733 && owner_348->sequence_index_13e==1)
       || (owner_348->action_id_13c==733 && owner_348->sequence_index_13e==2)) {}
    else RETIRE();
    FINISH();
}

}
case 998: {

    rotation_12c+=5.0;
    if(sequence_index_13e==0) {
        if(owner_348->action_id_13c>153 && owner_348->action_id_13c<158) {x_ec=static_cast<float>(57*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+60.0);}
        if(owner_348->action_id_13c>149 && owner_348->action_id_13c<154) {x_ec=static_cast<float>(57*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+94.0);}
        if(owner_348->action_id_13c==158) {x_ec=static_cast<float>(57*facing_104+owner_348->x_ec);y_f0=static_cast<float>(owner_348->y_f0+100.0);}
        if(owner_348->action_id_13c<150 || owner_348->action_id_13c>158) {next_sequence_block();owner_348->byte_751=0;}
    }
    if(sequence_index_13e==1) {if(color_a_113>=10) color_a_113-=10; else RETIRE();}FINISH();

}
case 999: {

    switch(sequence_index_13e){case 0:case 1: {
        owner_348->x_ec=x_ec;if(x_ec>1480.0f || x_ec<-200.0) RETIRE();
        if(sequence_index_13e>=1) velocity_y_f8-=gravity_100;
    }
    break;}
    x_ec=facing_104*velocity_x_f4+x_ec;y_f0+=velocity_y_f8;
    if(advance_frame()) retire();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) {velocity_x_f4=15.0f;velocity_y_f8=15.0f;gravity_100=0.2f;}
    return;

}
default: update_default_action(); return;
}
}
}
