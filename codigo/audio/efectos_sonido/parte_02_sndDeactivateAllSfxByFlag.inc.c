
/**
 * 9C6C    7000906C
 * Similar to sndDeactivate, but iterates the global list and deactivates
 * items with the same unk3e flag.
 *
 * @param flag flag bitmask to match item on.
 */
void sndDeactivateAllSfxByFlag(u8 flag)
{
    OSIntMask mask;
    ALSndpEvent evt;
    ALSoundState *item;

    mask = osSetIntMask(OS_IM_NONE);

    item = (ALSoundState *)D_800243E4.node.next;
    while (item != NULL)
    {
        evt.common.type = AL_SNDP_DEACTIVATE_EVT;
        evt.common.state = item;

        if ((item->unk3e & flag) == flag)
        {
            item->unk3e = (s8) (item->unk3e & (~(s16)(0x10)));
            alEvtqPostEvent(&g_sndPlayerPtr->evtq, (ALEvent *)&evt, 0);
        }

        item = (ALSoundState *)item->link.next;
    }

    osSetIntMask(mask);
}

/**
 * 9D24    70009124
 *     redirect to 7000906C: A0=1
 */
void sndDeactivateAllSfxByFlag_1(void)
{
    sndDeactivateAllSfxByFlag(1);
}

/**
 * 9D44    70009144
 *     redirect to 7000906C: A0=11
 */
void sndDeactivateAllSfxByFlag_11(void)
{
    sndDeactivateAllSfxByFlag(0x11);
}

/**
 * 9D64    70009164
 *     redirect to 7000906C: A0=3
 */
void sndDeactivateAllSfxByFlag_3(void)
{
    sndDeactivateAllSfxByFlag(3);
}

/**
 * 9D84    70009184
 * Calls alEvtqPostEvent with the method parameters and delta=0.
 *
 * @param state sound state.
 * @param eventType type of event to post.
 * @param arg2 event data value (interpretation depends on eventType).
 */
void sndCreatePostEvent(ALSoundState *state, s16 eventType, s32 arg2)
{
    ALSndpEvent evt;

    evt.common.type = eventType;
    evt.common.state = state;
    evt.unks32.val8 = arg2;

    if (state != NULL)
    {
        alEvtqPostEvent(&g_sndPlayerPtr->evtq, (ALEvent *)&evt, 0);
    }
}

/**
 * 9DC8    700091C8
 *     redirect to 70009264: A0=0
 */
u16 sndGetSfxSlotFirstNaturalVolume(void)
{
    return sndGetSfxSlotNaturalVolume(0);
}

/**
 * 9DE8    700091E8
 */
void sndApplyVolumeAllSfxSlot(u16 volume)
{
    u8 i;

    for (i = 0; i < SFX_SLOT_COUNT; i++)
    {
        sndSetSfxSlotVolume(i, volume);
    }
}

/**
 * 9E38    70009238
 */
void sndSetScalerApplyVolumeAllSfxSlot(f32 volumeScale)
{
    g_sndSfxVolumeScale = volumeScale;
    sndApplyVolumeAllSfxSlot(sndGetSfxSlotFirstNaturalVolume());
}

/**
 * 9E64    70009264
 *     V0= halfword A0 in table at [80063BA8]; fries T6,T7,T8,T9
 */
u16 sndGetSfxSlotNaturalVolume(u8 sfxIndex)
{
    return g_sndSfxSlotNaturalVolume[sfxIndex];
}

/**
 * 9E84    70009284
 */
void sndSetSfxSlotVolume(u8 sfxIndex, u16 volume)
{
    // Not sure if these are debug leftovers, or is the type `ALSndpEvent` wrong?
    u32 unused[2];

    ALSndpEvent evt;
    ALSoundState *item;

    item = (ALSoundState *)D_800243E4.node.next;

    g_sndSfxSlotNaturalVolume[sfxIndex] = volume;
    g_sndSfxSlotVolume[sfxIndex] = (s16) ((f32) volume * g_sndSfxVolumeScale);

    while (item != NULL)
    {
        if (item->sound != NULL)
        {
            if ((item->sound->keyMap->keyMin & 0x3f) == sfxIndex)
            {
                evt.common.type = AL_SNDP_RELEASE_EVT;
                evt.common.state = item;

                alEvtqPostEvent(&g_sndPlayerPtr->evtq, (ALEvent *)&evt, 0);
            }
        }

        item = (ALSoundState *)item->link.next;
    }
}
