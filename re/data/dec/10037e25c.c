// ==== _ShowQueryCondition @ 10037e25c ====

/* CPageBid::_ShowQueryCondition() */

void __thiscall CPageBid::_ShowQueryCondition(CPageBid *this)

{
  undefined *puVar1;
  long *plVar2;
  undefined8 ****ppppuVar3;
  long *plVar4;
  undefined8 ***local_d8;
  undefined8 local_d0;
  ulong local_c8;
  char local_c0 [136];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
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
  local_d8 = (undefined8 ****)0x0;
  local_d0 = 0;
  local_c8 = 0;
  if (*(int *)(this + 0x7e0) < 1) {
    ppppuVar3 = &local_d8;
  }
  else {
    _sprintf(local_c0,"%d");
    std::string::assign((char *)&local_d8);
    ppppuVar3 = (undefined8 ****)local_d8;
    if (-1 < (long)local_c8) {
      ppppuVar3 = &local_d8;
    }
  }
  puVar1 = PTR_s_instance_100f7db78;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x290),
             ppppuVar3,0,0,0);
  if ((long)local_c8 < 0) {
    *(undefined1 *)local_d8 = 0;
    local_d0 = 0;
  }
  else {
    local_d8 = (undefined8 ***)((ulong)local_d8 & 0xffffffffffffff00);
    local_c8 = local_c8 & 0xffffffffffffff;
  }
  if (0 < *(int *)(this + 0x7e4)) {
    _sprintf(local_c0,"%d");
    std::string::assign((char *)&local_d8);
  }
  ppppuVar3 = (undefined8 ****)local_d8;
  if (-1 < (long)local_c8) {
    ppppuVar3 = &local_d8;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x298),ppppuVar3,0,0,0);
  plVar2 = (long *)MenuUI::CBidQualityData::GetData
                             ((CBidQualityData *)(this + 0xab8),*(int *)(this + 0xad8));
  if (plVar2 == (long *)0x0) {
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x2b0),"",0,0,0);
  }
  else {
    plVar4 = plVar2;
    if (*(char *)((long)plVar2 + 0x1c) == '\x01') {
      if (*(char *)((long)plVar2 + 0x17) < '\0') {
        plVar4 = (long *)*plVar2;
      }
      plVar2 = (long *)((long)&DAT_100ff08fe + 2);
    }
    else {
      if (*(char *)((long)plVar2 + 0x17) < '\0') {
        plVar4 = (long *)*plVar2;
      }
      plVar2 = plVar2 + 3;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x2b0),plVar4,(int)*plVar2,1
              );
  }
  plVar2 = (long *)MenuUI::CBidTypeData::GetData
                             ((CBidTypeData *)(this + 0xd88),*(int *)(this + 0xda8));
  if (plVar2 == (long *)0x0) {
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x2a0),"",0,0,0);
  }
  else {
    if (*(char *)((long)plVar2 + 0x17) < '\0') {
      plVar2 = (long *)*plVar2;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x2a0),plVar2,DAT_100ff08c0,
               1);
  }
  plVar2 = (long *)MenuUI::CBidSubTypeData::GetData
                             ((CBidSubTypeData *)(this + 0x1058),*(int *)(this + 0x1180));
  if (plVar2 == (long *)0x0) {
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x2a8),"",0,0,0);
  }
  else {
    if (*(char *)((long)plVar2 + 0x17) < '\0') {
      plVar2 = (long *)*plVar2;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x2a8),plVar2,DAT_100ff08c0,
               1);
  }
  if ((long)local_c8 < 0) {
    operator_delete(local_d8);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
