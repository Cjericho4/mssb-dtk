    Gap80032038TexObj texObj;
    Gap80032038TlutObj tlutObj;
    Gap80032038TexEntry* entry;

    if (textures == NULL) {
        GXSetTevOrder(0, 0, 0, 4);
        return;
    }
    GXSetTevOrder(0, 0, 1, 4);
    entry = &textures->entries[textures->entries[index].link];
    if (entry->tlut != NULL) {
        GXInitTexObjCI(&texObj, entry->image, entry->width, entry->height, entry->format, wrapS, wrapT, 0, 0);
        GXInitTlutObj(&tlutObj, entry->tlut, entry->tlutFormat, entry->tlutEntries);
        GXLoadTlut(&tlutObj, 0);
    } else {
        GXInitTexObj(&texObj, entry->image, entry->width, entry->height, entry->format, wrapS, wrapT, 0);
    }
    GXInitTexObjLOD(&texObj, 1, 1, entry->minLod, entry->maxLod, entry->lodBias, 0, 0, 0);
    GXLoadTexObj(&texObj, 1);
