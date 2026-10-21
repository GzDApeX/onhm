// ==== HandleRuntimeSampleAck @ 100036944 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleRuntimeSampleAck(INetPacket&) */

void __thiscall CGameSession::HandleRuntimeSampleAck(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  long lVar7;
  ulong uStack_f8;
  uint uStack_ec;
  Ack aAStack_e8 [4];
  int iStack_e4;
  int iStack_e0;
  uint uStack_dc;
  int iStack_d8;
  int iStack_d4;
  uchar auStack_d0 [16];
  uchar auStack_c0 [32];
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  long lStack_28;
  
  lStack_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar2 = System::CurrentTimeMillis();
  iVar3 = RuntimeSample::Window::IsTransportExpired((Window *)&DAT_100fdbcf8,uVar2);
  if (iVar3 == 0) {
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar6 = *(ulong *)(param_1 + 0x18);
    if ((uVar5 - uVar6 == 0x38) && (DAT_100fdc0b8 == 2 && DAT_100fdc150 != '\0')) {
      lVar4 = 0;
      lVar7 = *(long *)(param_1 + 0x10);
      do {
        uVar1 = uVar6 + 1;
        if (uVar1 <= uVar5) {
          *(undefined1 *)((long)&uStack_a0 + lVar4) = *(undefined1 *)(lVar7 + uVar6);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar6 = uVar1;
        }
        lVar4 = lVar4 + 1;
      } while (lVar4 != 0x38);
      uStack_ec = 0;
      uStack_f8 = 0;
      auStack_c0[8] = '\0';
      auStack_c0[9] = '\0';
      auStack_c0[10] = '\0';
      auStack_c0[0xb] = '\0';
      auStack_c0[0xc] = '\0';
      auStack_c0[0xd] = '\0';
      auStack_c0[0xe] = '\0';
      auStack_c0[0xf] = '\0';
      auStack_c0[0] = '\0';
      auStack_c0[1] = '\0';
      auStack_c0[2] = '\0';
      auStack_c0[3] = '\0';
      auStack_c0[4] = '\0';
      auStack_c0[5] = '\0';
      auStack_c0[6] = '\0';
      auStack_c0[7] = '\0';
      auStack_c0[0x18] = '\0';
      auStack_c0[0x19] = '\0';
      auStack_c0[0x1a] = '\0';
      auStack_c0[0x1b] = '\0';
      auStack_c0[0x1c] = '\0';
      auStack_c0[0x1d] = '\0';
      auStack_c0[0x1e] = '\0';
      auStack_c0[0x1f] = '\0';
      auStack_c0[0x10] = '\0';
      auStack_c0[0x11] = '\0';
      auStack_c0[0x12] = '\0';
      auStack_c0[0x13] = '\0';
      auStack_c0[0x14] = '\0';
      auStack_c0[0x15] = '\0';
      auStack_c0[0x16] = '\0';
      auStack_c0[0x17] = '\0';
      uVar6 = RuntimeSample::LoadRuntimeKey(&uStack_ec,auStack_c0,&uStack_f8);
      if ((uVar6 & 1) != 0) {
        RuntimeSample::Ack::Ack(aAStack_e8);
        iVar3 = RuntimeSample::DecodeAck((uchar *)&uStack_a0,0x38,auStack_c0,uStack_f8,aAStack_e8);
        if ((((iVar3 != 0) && (iStack_e4 == DAT_100fdc0dc)) && (iStack_e0 == DAT_100fdc1f4)) &&
           (((uStack_dc == uStack_ec && (iStack_d8 == 0x79)) && (iStack_d4 == 0x30e0a)))) {
          iVar3 = RuntimeSample::ConstantTimeEqual(auStack_d0,&DAT_100fdc1e1,0x10);
          auStack_c0[0] = '\0';
          auStack_c0[1] = '\0';
          auStack_c0[2] = '\0';
          auStack_c0[3] = '\0';
          auStack_c0[4] = '\0';
          auStack_c0[5] = '\0';
          auStack_c0[6] = '\0';
          auStack_c0[7] = '\0';
          auStack_c0[8] = '\0';
          auStack_c0[9] = '\0';
          auStack_c0[10] = '\0';
          auStack_c0[0xb] = '\0';
          auStack_c0[0xc] = '\0';
          auStack_c0[0xd] = '\0';
          auStack_c0[0xe] = '\0';
          auStack_c0[0xf] = '\0';
          auStack_c0[0x10] = '\0';
          auStack_c0[0x11] = '\0';
          auStack_c0[0x12] = '\0';
          auStack_c0[0x13] = '\0';
          auStack_c0[0x14] = '\0';
          auStack_c0[0x15] = '\0';
          auStack_c0[0x16] = '\0';
          auStack_c0[0x17] = '\0';
          auStack_c0[0x18] = '\0';
          auStack_c0[0x19] = '\0';
          auStack_c0[0x1a] = '\0';
          auStack_c0[0x1b] = '\0';
          auStack_c0[0x1c] = '\0';
          auStack_c0[0x1d] = '\0';
          auStack_c0[0x1e] = '\0';
          auStack_c0[0x1f] = '\0';
          if (iVar3 != 0) {
            FUN_100065d78();
          }
          goto LAB_100066810;
        }
      }
      auStack_c0[0] = '\0';
      auStack_c0[1] = '\0';
      auStack_c0[2] = '\0';
      auStack_c0[3] = '\0';
      auStack_c0[4] = '\0';
      auStack_c0[5] = '\0';
      auStack_c0[6] = '\0';
      auStack_c0[7] = '\0';
      auStack_c0[8] = '\0';
      auStack_c0[9] = '\0';
      auStack_c0[10] = '\0';
      auStack_c0[0xb] = '\0';
      auStack_c0[0xc] = '\0';
      auStack_c0[0xd] = '\0';
      auStack_c0[0xe] = '\0';
      auStack_c0[0xf] = '\0';
      auStack_c0[0x10] = '\0';
      auStack_c0[0x11] = '\0';
      auStack_c0[0x12] = '\0';
      auStack_c0[0x13] = '\0';
      auStack_c0[0x14] = '\0';
      auStack_c0[0x15] = '\0';
      auStack_c0[0x16] = '\0';
      auStack_c0[0x17] = '\0';
      auStack_c0[0x18] = '\0';
      auStack_c0[0x19] = '\0';
      auStack_c0[0x1a] = '\0';
      auStack_c0[0x1b] = '\0';
      auStack_c0[0x1c] = '\0';
      auStack_c0[0x1d] = '\0';
      auStack_c0[0x1e] = '\0';
      auStack_c0[0x1f] = '\0';
    }
  }
  else {
    RuntimeSample::Window::ClearSealedSnapshot((Window *)&DAT_100fdbcf8);
    RuntimeSample::Challenge::Challenge((Challenge *)&uStack_a0);
    lVar4 = 0;
    ram0x000100fdc120 = uStack_58;
    ram0x000100fdc118 = uStack_60;
    ram0x000100fdc130 = uStack_48;
    ram0x000100fdc128 = uStack_50;
    ram0x000100fdc140 = uStack_38;
    ram0x000100fdc138 = uStack_40;
    ram0x000100fdc148 = uStack_30;
    uRam0000000100fdc0e0 = uStack_98;
    _DAT_100fdc0d8 = uStack_a0;
    uRam0000000100fdc0f0 = uStack_88;
    _DAT_100fdc0e8 = uStack_90;
    uRam0000000100fdc100 = uStack_78;
    _DAT_100fdc0f8 = uStack_80;
    uRam0000000100fdc110 = uStack_68;
    _DAT_100fdc108 = uStack_70;
    do {
      (&DAT_100fdc151)[lVar4] = 0;
      lVar4 = lVar4 + 1;
    } while (lVar4 != 0xa0);
    DAT_100fdc150 = '\0';
    DAT_100fdc1f4 = 0;
  }
LAB_100066810:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == lStack_28) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
