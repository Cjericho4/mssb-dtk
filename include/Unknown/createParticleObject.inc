    Gap80032038Obj* prev;

    if (obj == NULL) {
        return NULL;
    }
    lbl_803CBC80 = lbl_803CBC80->next;
    obj->active = (u32)callback;
    obj->unk16 = priority;
    obj->id = id;
    obj->flag = 1;
    obj->unk14 = unk14;
    obj->next = NULL;
    obj->prev = NULL;
    prev = (Gap80032038Obj*)&lbl_803CBC84;
    while (prev->next != NULL && prev->next->unk16 < obj->unk16) {
        prev = prev->next;
    }
    obj->next = prev->next;
    if (obj->next != NULL) {
        obj->next->prev = obj;
    }
    obj->prev = prev;
    prev->next = obj;
    return obj;
