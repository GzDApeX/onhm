// ==== UpdateUI @ 10036cab0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MenuUI::CSubItemRemainTime::UpdateUI() */

void __thiscall MenuUI::CSubItemRemainTime::UpdateUI(CSubItemRemainTime *this)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  char *pcVar5;
  undefined8 in_x6;
  undefined8 in_x7;
  uint uVar6;
  ulong uVar7;
  char local_a0 [72];
  long local_58;
  
  uVar4 = DAT_100ff02d8;
  uVar1 = DAT_100ff02cc;
  uVar2 = ram0x000100ff0290;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = *(uint *)(this + 0xc);
  uVar6 = (uVar3 % 0xe10) / 0x3c;
  local_a0[0x28] = '\0';
  local_a0[0x29] = '\0';
  local_a0[0x2a] = '\0';
  local_a0[0x2b] = '\0';
  local_a0[0x2c] = '\0';
  local_a0[0x2d] = '\0';
  local_a0[0x2e] = '\0';
  local_a0[0x2f] = '\0';
  local_a0[0x20] = '\0';
  local_a0[0x21] = '\0';
  local_a0[0x22] = '\0';
  local_a0[0x23] = '\0';
  local_a0[0x24] = '\0';
  local_a0[0x25] = '\0';
  local_a0[0x26] = '\0';
  local_a0[0x27] = '\0';
  local_a0[0x38] = '\0';
  local_a0[0x39] = '\0';
  local_a0[0x3a] = '\0';
  local_a0[0x3b] = '\0';
  local_a0[0x3c] = '\0';
  local_a0[0x3d] = '\0';
  local_a0[0x3e] = '\0';
  local_a0[0x3f] = '\0';
  local_a0[0x30] = '\0';
  local_a0[0x31] = '\0';
  local_a0[0x32] = '\0';
  local_a0[0x33] = '\0';
  local_a0[0x34] = '\0';
  local_a0[0x35] = '\0';
  local_a0[0x36] = '\0';
  local_a0[0x37] = '\0';
  if (uVar3 % 0xe10 < 0x3c && uVar3 - 1 < 0xe0f) {
    uVar6 = 1;
  }
  local_a0[8] = '\0';
  local_a0[9] = '\0';
  local_a0[10] = '\0';
  local_a0[0xb] = '\0';
  local_a0[0xc] = '\0';
  local_a0[0xd] = '\0';
  local_a0[0xe] = '\0';
  local_a0[0xf] = '\0';
  local_a0[0] = '\0';
  local_a0[1] = '\0';
  local_a0[2] = '\0';
  local_a0[3] = '\0';
  local_a0[4] = '\0';
  local_a0[5] = '\0';
  local_a0[6] = '\0';
  local_a0[7] = '\0';
  local_a0[0x18] = '\0';
  local_a0[0x19] = '\0';
  local_a0[0x1a] = '\0';
  local_a0[0x1b] = '\0';
  local_a0[0x1c] = '\0';
  local_a0[0x1d] = '\0';
  local_a0[0x1e] = '\0';
  local_a0[0x1f] = '\0';
  local_a0[0x10] = '\0';
  local_a0[0x11] = '\0';
  local_a0[0x12] = '\0';
  local_a0[0x13] = '\0';
  local_a0[0x14] = '\0';
  local_a0[0x15] = '\0';
  local_a0[0x16] = '\0';
  local_a0[0x17] = '\0';
  if (uVar3 < 0xe10) {
    pcVar5 = (char *)CStringManager::GetString(0x4f7);
  }
  else {
    uVar6 = uVar3 / 0xe10;
    if (0x2f < uVar3 / 0xe10) {
      uVar6 = 0x30;
    }
    pcVar5 = (char *)CStringManager::GetString(0x4f6);
  }
  uVar7 = (ulong)uVar6;
  _sprintf(local_a0,pcVar5);
  if (0xe0 < uVar3 >> 7) {
    uVar1 = uVar4;
  }
  if (0xe0 < uVar3 >> 5) {
    uVar2 = uVar1;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x18),
             local_a0,uVar2,0,0,in_x6,in_x7,uVar7);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
