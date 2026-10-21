// ==== displayCallback @ 100286c64 ====

/* DlgPVPBattleResult::displayCallback(int, int, long) */

void __thiscall
DlgPVPBattleResult::displayCallback(DlgPVPBattleResult *this,int param_1,int param_2,long param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int local_d0;
  int iStack_cc;
  int local_c8;
  int iStack_c4;
  char local_c0 [136];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((((*(long *)PTR_s_instance_100f7db78 != 0) &&
       ((DAT_100fd7878 == '\b' || DAT_100fd7878 == '\x04') && (ulong)param_3 < 8)) &&
      ((((uint)param_3 >> 1 & 1) == 0 || (DAT_100fd7878 != '\x04')))) &&
     (*(byte *)(&DAT_100fd7748 + (param_3 & 3U) * 5 + ((ulong)param_3 >> 2) * 0x15) - 1 < 4)) {
    fVar3 = _scaling_Y * (float)param_2;
    fVar1 = _scaling_Y * 18.0;
    fVar4 = _scaling_X * (float)param_1;
    fVar2 = _scaling_X * 18.0;
    local_c0[0x68] = '\0';
    local_c0[0x69] = '\0';
    local_c0[0x6a] = '\0';
    local_c0[0x6b] = '\0';
    local_c0[0x6c] = '\0';
    local_c0[0x6d] = '\0';
    local_c0[0x6e] = '\0';
    local_c0[0x6f] = '\0';
    local_c0[0x60] = '\0';
    local_c0[0x61] = '\0';
    local_c0[0x62] = '\0';
    local_c0[99] = '\0';
    local_c0[100] = '\0';
    local_c0[0x65] = '\0';
    local_c0[0x66] = '\0';
    local_c0[0x67] = '\0';
    local_c0[0x78] = '\0';
    local_c0[0x79] = '\0';
    local_c0[0x7a] = '\0';
    local_c0[0x7b] = '\0';
    local_c0[0x7c] = '\0';
    local_c0[0x7d] = '\0';
    local_c0[0x7e] = '\0';
    local_c0[0x7f] = '\0';
    local_c0[0x70] = '\0';
    local_c0[0x71] = '\0';
    local_c0[0x72] = '\0';
    local_c0[0x73] = '\0';
    local_c0[0x74] = '\0';
    local_c0[0x75] = '\0';
    local_c0[0x76] = '\0';
    local_c0[0x77] = '\0';
    local_c0[0x48] = '\0';
    local_c0[0x49] = '\0';
    local_c0[0x4a] = '\0';
    local_c0[0x4b] = '\0';
    local_c0[0x4c] = '\0';
    local_c0[0x4d] = '\0';
    local_c0[0x4e] = '\0';
    local_c0[0x4f] = '\0';
    local_c0[0x40] = '\0';
    local_c0[0x41] = '\0';
    local_c0[0x42] = '\0';
    local_c0[0x43] = '\0';
    local_c0[0x44] = '\0';
    local_c0[0x45] = '\0';
    local_c0[0x46] = '\0';
    local_c0[0x47] = '\0';
    local_c0[0x58] = '\0';
    local_c0[0x59] = '\0';
    local_c0[0x5a] = '\0';
    local_c0[0x5b] = '\0';
    local_c0[0x5c] = '\0';
    local_c0[0x5d] = '\0';
    local_c0[0x5e] = '\0';
    local_c0[0x5f] = '\0';
    local_c0[0x50] = '\0';
    local_c0[0x51] = '\0';
    local_c0[0x52] = '\0';
    local_c0[0x53] = '\0';
    local_c0[0x54] = '\0';
    local_c0[0x55] = '\0';
    local_c0[0x56] = '\0';
    local_c0[0x57] = '\0';
    local_c0[0x28] = '\0';
    local_c0[0x29] = '\0';
    local_c0[0x2a] = '\0';
    local_c0[0x2b] = '\0';
    local_c0[0x2c] = '\0';
    local_c0[0x2d] = '\0';
    local_c0[0x2e] = '\0';
    local_c0[0x2f] = '\0';
    local_c0[0x20] = '\0';
    local_c0[0x21] = '\0';
    local_c0[0x22] = '\0';
    local_c0[0x23] = '\0';
    local_c0[0x24] = '\0';
    local_c0[0x25] = '\0';
    local_c0[0x26] = '\0';
    local_c0[0x27] = '\0';
    local_c0[0x38] = '\0';
    local_c0[0x39] = '\0';
    local_c0[0x3a] = '\0';
    local_c0[0x3b] = '\0';
    local_c0[0x3c] = '\0';
    local_c0[0x3d] = '\0';
    local_c0[0x3e] = '\0';
    local_c0[0x3f] = '\0';
    local_c0[0x30] = '\0';
    local_c0[0x31] = '\0';
    local_c0[0x32] = '\0';
    local_c0[0x33] = '\0';
    local_c0[0x34] = '\0';
    local_c0[0x35] = '\0';
    local_c0[0x36] = '\0';
    local_c0[0x37] = '\0';
    local_c0[8] = '\0';
    local_c0[9] = '\0';
    local_c0[10] = '\0';
    local_c0[0xb] = '\0';
    local_c0[0xc] = '\0';
    local_c0[0xd] = '\0';
    local_c0[0xe] = '\0';
    local_c0[0xf] = '\0';
    local_c0[0] = '\0';
    local_c0[1] = '\0';
    local_c0[2] = '\0';
    local_c0[3] = '\0';
    local_c0[4] = '\0';
    local_c0[5] = '\0';
    local_c0[6] = '\0';
    local_c0[7] = '\0';
    local_c0[0x18] = '\0';
    local_c0[0x19] = '\0';
    local_c0[0x1a] = '\0';
    local_c0[0x1b] = '\0';
    local_c0[0x1c] = '\0';
    local_c0[0x1d] = '\0';
    local_c0[0x1e] = '\0';
    local_c0[0x1f] = '\0';
    local_c0[0x10] = '\0';
    local_c0[0x11] = '\0';
    local_c0[0x12] = '\0';
    local_c0[0x13] = '\0';
    local_c0[0x14] = '\0';
    local_c0[0x15] = '\0';
    local_c0[0x16] = '\0';
    local_c0[0x17] = '\0';
    _strcpy(local_c0,(&_s_class_icon)
                     [(uint)*(byte *)(&DAT_100fd7748 +
                                     (param_3 & 3U) * 5 + ((ulong)param_3 >> 2) * 0x15)]);
    local_d0 = (int)fVar4;
    iStack_cc = (int)fVar3;
    local_c8 = (int)fVar4 + (int)fVar2;
    iStack_c4 = (int)fVar3 + (int)fVar1;
    this = (DlgPVPBattleResult *)
           drawIconCallBack(&local_d0,0,*(undefined8 *)(_s_irrDevice + 0x20),local_c0,0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(this);
}
