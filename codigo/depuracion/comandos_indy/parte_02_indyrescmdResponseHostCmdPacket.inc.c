
s32 indyrescmdResponseHostCmdPacket(s32 readsize, s32 writesize, u32 *response)
{
    indy_resource_entry_typeC cmd;

    indycmdRecieveCommand((u8 *)&cmd, 0x18);

    if (cmd.entry.resourceID != INDYMAGIC)
    {
        return FALSE;
    }
    
    if (cmd.entry.type != 0xC)
    {
        return FALSE;
    }

    if (cmd.entry.size != 0x18)
    {
        return FALSE;
    }

    if (cmd.entry.readsize != readsize)
    {
        return FALSE;
    }

    if (cmd.entry.writesize != writesize)
    {
        return FALSE;
    }

    *response = cmd.data;

    return TRUE;
}


s32 response_indyrescmd_1_4_2(u8 *response)
{
    indyrescmdResponseSize(0x18,0x18);
    post_indyrescmd_istype4_correctvalue(0x14,0x14,response);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 indycmdAckHostCheckFileExists(u8 *response1,u8 *response2)
{
    indyrescmdResponseSize(0x1c,0x1c);
    indyrescmdResponseFileExists(0x14,0x14,response1,response2);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 indycmdReceiveFile(u8 *response1,u8 *response2,u32 childsize,u8 *child)
{
    indyrescmdResponseSize(0,0x20);
    indyrescmdResponseRecieveFile(0x14,0x14,response1,response2,childsize,child);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 indycmdAckSendDump(u8 *param_1)
{
    indyrescmdResponseSize(0x18,0x18);
    indyrescmdResponseSendDump(0x14,0x14,param_1);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 indycmdReceiveRamRom(u32 *param_1,u32 *param_2,u32 *param_3)
{
    indyrescmdResponseSize(0x20,0x20);
    indyrescmdResponseRecieveRamRom(0x14,0x14,param_1,param_2,param_3);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 indycmdAckHostExportFile(u8 *response)
{
    indyrescmdResponseSize(0x18,0x18);
    indyrescmdResponseHostExportFile(0x14,0x14,response);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 indycmdAckHostCmdPacket(u8 *response)
{
    indyrescmdResponseSize(0x18,0x18);
    indyrescmdResponseHostCmdPacket(0x14,0x14,response);
    indyrescmdResponseEnd(0,0);

    return TRUE;
}


s32 response_indyrescmd_curr_matches_expected(s32 readsize, s32 writesize)
{
    struct indy_resource_entry_header cmd;

    indycmdRecieveCommand((u8 *)&cmd, 0x14);
    if (cmd.resourceID != INDYMAGIC)
    {
        return FALSE;
    }
    
    if ((readsize != 0) && (cmd.readsize != readsize))
    {
        return FALSE;
    }

    if ((writesize != 0) && (cmd.writesize != writesize))
    {
        return FALSE;
    }

    return TRUE;
}

