// ==== SetValue @ 10036d008 ====

/* MenuUI::CAuctionFootnote::SetValue(unsigned int, int, int) */

void MenuUI::CAuctionFootnote::SetValue(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined *puVar2;
  ulong uVar3;
  char *pcVar4;
  int in_w3;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar5;
  ulong uVar6;
  char local_c0 [136];
  long local_38;
  
  uVar3 = (ulong)param_1;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  CPrice::_SetPrice(param_1 + 0x30,SUB41(param_2,0),(SColor *)0x1);
  uVar1 = in_w3 / 0x19;
  if (0 < in_w3 % 0x19) {
    uVar1 = uVar1 + 1;
  }
  uVar5 = (ulong)uVar1;
  if ((int)uVar1 <= param_3) {
    param_3 = uVar1;
  }
  uVar6 = (ulong)(uint)param_3;
  *(int *)(uVar3 + 0x70) = param_3;
  *(uint *)(uVar3 + 0x74) = uVar1;
  *(int *)(uVar3 + 0x78) = in_w3;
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
  _sprintf(local_c0,"%d/%d");
  puVar2 = PTR_s_instance_100f7db78;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(uVar3 + 0x20),
             local_c0,0,0,0,in_x6,in_x7,uVar6,uVar5);
  pcVar4 = (char *)CStringManager::GetString(0x370);
  uVar5 = (ulong)*(uint *)(uVar3 + 0x78);
  _snprintf(local_c0,0x80,pcVar4);
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar2 + 8),*(undefined8 *)(uVar3 + 0x28),local_c0,0,0,0,in_x6,
             in_x7,uVar5);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
