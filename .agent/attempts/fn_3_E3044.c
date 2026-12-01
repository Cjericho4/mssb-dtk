/* 2 schedule differences move one lbz. Use fn_3_E3044(struct CastleRotObj*) in the unit header. */
extern const f32 lbl_3_rodata_2AC0;
void fn_3_E3044(CastleRotObj* obj) {
    f32 speed = obj->anim->speed;
    s32 index = obj->animIndex;
    f32 ang;
    f32 x;
    f32 z;
    f32 t;

    if ((s32)index == 7) {
        obj->curRotation += obj->rotSpeed;
        CTRLSetRotation(&obj->control, 0.0f, obj->curRotation, 0.0f);
        return;
    }
    if (obj->animTime >= 20.0 && obj->animTime - speed < 20.0) {
        ang = obj->launchAngle;
        ang = lbl_3_rodata_2AC0 * ang;
        t = sin(ang);
        x = obj->pos.x + obj->scale * (5.0 * t);
        t = cos(ang);
        z = obj->pos.z + obj->scale * (-5.0 * t);
        g_Ball.AtBat_Contact_BallPos.x = x;
        g_Ball.AtBat_Contact_BallPos.y = 2.0 * obj->scale;
        g_Ball.AtBat_Contact_BallPos.z = z;
        t = sin(ang);
        g_Ball.physicsSubstruct.velocity.x = 0.1 * t;
        g_Ball.physicsSubstruct.velocity.y = 0.0f;
        t = cos(ang);
        g_Ball.physicsSubstruct.velocity.z = 0.1 * -t;
        fn_3_65F4();
        obj->unkCA = 0;
        playCastleSound(1);
    }
}
