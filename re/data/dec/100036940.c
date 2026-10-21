// ==== HandleRuntimeSampleChallenge @ 100036940 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleRuntimeSampleChallenge(INetPacket&) */

void __thiscall CGameSession::HandleRuntimeSampleChallenge(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  long lVar6;
  ulong uVar7;
  ulong uVar8;
  long lVar9;
  undefined4 *puVar10;
  ulong uStack_1d8;
  uint uStack_1cc;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  Challenge CStack_128;
  char cStack_127;
  undefined6 uStack_126;
  int iStack_120;
  undefined4 uStack_11c;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  uchar auStack_b0 [44];
  long lStack_84;
  long lStack_7c;
  long lStack_74;
  long lStack_6c;
  long lStack_64;
  long lStack_5c;
  long lStack_54;
  int iStack_4c;
  long lStack_48;
  
  lStack_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = System::CurrentTimeMillis();
  iVar4 = RuntimeSample::Window::IsTransportExpired((Window *)&DAT_100fdbcf8,uVar3);
  if (iVar4 != 0) {
    RuntimeSample::Window::ClearSealedSnapshot((Window *)&DAT_100fdbcf8);
    RuntimeSample::Challenge::Challenge((Challenge *)&uStack_1c8);
    lVar6 = 0;
    DAT_100fdc144._4_4_ = (undefined4)uStack_158;
    DAT_100fdc14c = (int)((ulong)uStack_158 >> 0x20);
    DAT_100fdc11c._4_4_ = (undefined4)uStack_180;
    DAT_100fdc124._0_4_ = (undefined4)((ulong)uStack_180 >> 0x20);
    DAT_100fdc114._4_4_ = (undefined4)uStack_188;
    DAT_100fdc11c._0_4_ = (undefined4)((ulong)uStack_188 >> 0x20);
    DAT_100fdc12c._4_4_ = (undefined4)uStack_170;
    DAT_100fdc134._0_4_ = (undefined4)((ulong)uStack_170 >> 0x20);
    DAT_100fdc124._4_4_ = (undefined4)uStack_178;
    DAT_100fdc12c._0_4_ = (undefined4)((ulong)uStack_178 >> 0x20);
    DAT_100fdc13c._4_4_ = (undefined4)uStack_160;
    DAT_100fdc144._0_4_ = (undefined4)((ulong)uStack_160 >> 0x20);
    DAT_100fdc134._4_4_ = (undefined4)uStack_168;
    DAT_100fdc13c._0_4_ = (undefined4)((ulong)uStack_168 >> 0x20);
    uRam0000000100fdc0e0 = uStack_1c0;
    _DAT_100fdc0d8 = uStack_1c8;
    uRam0000000100fdc0f0 = uStack_1b0;
    _DAT_100fdc0e8 = uStack_1b8;
    uRam0000000100fdc100 = uStack_1a0;
    _DAT_100fdc0f8 = uStack_1a8;
    uRam0000000100fdc110 = (undefined4)uStack_190;
    DAT_100fdc114._0_4_ = (undefined4)((ulong)uStack_190 >> 0x20);
    _DAT_100fdc108 = uStack_198;
    do {
      (&DAT_100fdc151)[lVar6] = 0;
      lVar6 = lVar6 + 1;
    } while (lVar6 != 0xa0);
    DAT_100fdc150 = 0;
    DAT_100fdc1f4 = 0;
    goto LAB_1000664ec;
  }
  uVar7 = *(ulong *)(param_1 + 0x28);
  uVar8 = *(ulong *)(param_1 + 0x18);
  if (uVar7 - uVar8 != 0x3c) goto LAB_1000664ec;
  lVar6 = 0;
  lVar9 = *(long *)(param_1 + 0x10);
  do {
    uVar1 = uVar8 + 1;
    if (uVar1 <= uVar7) {
      *(undefined1 *)((long)&lStack_84 + lVar6) = *(undefined1 *)(lVar9 + uVar8);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar8 = uVar1;
    }
    lVar6 = lVar6 + 1;
  } while (lVar6 != 0x3c);
  uStack_1cc = 0;
  uStack_1d8 = 0;
  auStack_b0[8] = '\0';
  auStack_b0[9] = '\0';
  auStack_b0[10] = '\0';
  auStack_b0[0xb] = '\0';
  auStack_b0[0xc] = '\0';
  auStack_b0[0xd] = '\0';
  auStack_b0[0xe] = '\0';
  auStack_b0[0xf] = '\0';
  auStack_b0[0] = '\0';
  auStack_b0[1] = '\0';
  auStack_b0[2] = '\0';
  auStack_b0[3] = '\0';
  auStack_b0[4] = '\0';
  auStack_b0[5] = '\0';
  auStack_b0[6] = '\0';
  auStack_b0[7] = '\0';
  auStack_b0[0x18] = '\0';
  auStack_b0[0x19] = '\0';
  auStack_b0[0x1a] = '\0';
  auStack_b0[0x1b] = '\0';
  auStack_b0[0x1c] = '\0';
  auStack_b0[0x1d] = '\0';
  auStack_b0[0x1e] = '\0';
  auStack_b0[0x1f] = '\0';
  auStack_b0[0x10] = '\0';
  auStack_b0[0x11] = '\0';
  auStack_b0[0x12] = '\0';
  auStack_b0[0x13] = '\0';
  auStack_b0[0x14] = '\0';
  auStack_b0[0x15] = '\0';
  auStack_b0[0x16] = '\0';
  auStack_b0[0x17] = '\0';
  uVar8 = RuntimeSample::LoadRuntimeKey(&uStack_1cc,auStack_b0,&uStack_1d8);
  if ((uVar8 & 1) != 0) {
    RuntimeSample::Challenge::Challenge(&CStack_128);
    uVar8 = RuntimeSample::DecodeChallenge((uchar *)&lStack_84,0x3c,uStack_1cc,&CStack_128);
    if ((uVar8 & 1) != 0) {
      if (DAT_100fdc0b8 == 2) {
        if ((DAT_100fdc150 & 1) != 0) {
          auStack_b0[0] = '\0';
          auStack_b0[1] = '\0';
          auStack_b0[2] = '\0';
          auStack_b0[3] = '\0';
          auStack_b0[4] = '\0';
          auStack_b0[5] = '\0';
          auStack_b0[6] = '\0';
          auStack_b0[7] = '\0';
          auStack_b0[8] = '\0';
          auStack_b0[9] = '\0';
          auStack_b0[10] = '\0';
          auStack_b0[0xb] = '\0';
          auStack_b0[0xc] = '\0';
          auStack_b0[0xd] = '\0';
          auStack_b0[0xe] = '\0';
          auStack_b0[0xf] = '\0';
          auStack_b0[0x10] = '\0';
          auStack_b0[0x11] = '\0';
          auStack_b0[0x12] = '\0';
          auStack_b0[0x13] = '\0';
          auStack_b0[0x14] = '\0';
          auStack_b0[0x15] = '\0';
          auStack_b0[0x16] = '\0';
          auStack_b0[0x17] = '\0';
          auStack_b0[0x18] = '\0';
          auStack_b0[0x19] = '\0';
          auStack_b0[0x1a] = '\0';
          auStack_b0[0x1b] = '\0';
          auStack_b0[0x1c] = '\0';
          auStack_b0[0x1d] = '\0';
          auStack_b0[0x1e] = '\0';
          auStack_b0[0x1f] = '\0';
          if (((((((lStack_84 == CONCAT44(DAT_100fdc114._4_4_,(undefined4)DAT_100fdc114) &&
                   lStack_7c == CONCAT44(DAT_100fdc11c._4_4_,(undefined4)DAT_100fdc11c)) &&
                  lStack_74 == CONCAT44(DAT_100fdc124._4_4_,(undefined4)DAT_100fdc124)) &&
                 lStack_6c == CONCAT44(DAT_100fdc12c._4_4_,(undefined4)DAT_100fdc12c)) &&
                lStack_64 == CONCAT44(DAT_100fdc134._4_4_,(undefined4)DAT_100fdc134)) &&
               lStack_5c == CONCAT44(DAT_100fdc13c._4_4_,(undefined4)DAT_100fdc13c)) &&
              lStack_54 == CONCAT44(DAT_100fdc144._4_4_,(undefined4)DAT_100fdc144)) &&
              iStack_4c == DAT_100fdc14c) {
            FUN_100065e2c(this,1);
          }
          goto LAB_1000664ec;
        }
      }
      else if (cStack_127 == '\x01') {
        if ((((DAT_100fdc0b8 == 1) && ((DAT_100fdc0b4 & 1) != 0)) && (DAT_100fdc058 == iStack_120))
           && ((DAT_100fdc0b1 & 1) != 0)) goto LAB_100066350;
      }
      else if (DAT_100fdc0b8 == 0) {
        if ((DAT_100fdc0b4 & 1) == 0) {
          uVar3 = System::CurrentTimeMillis();
          RuntimeSample::Window::SealActiveForServerChallenge((Window *)&DAT_100fdbcf8,uVar3);
          if (DAT_100fdc0b4 == 1) goto LAB_100066350;
          bVar2 = false;
          puVar10 = (undefined4 *)0x0;
          uVar5 = 1;
        }
        else {
LAB_100066350:
          puVar10 = &DAT_100fdc058;
          uVar5 = 0;
          bVar2 = true;
        }
        iVar4 = RuntimeSample::EncodeResponse
                          (&CStack_128,uVar5,puVar10,0x79,0x30e0a,auStack_b0,uStack_1d8,&uStack_1c8)
        ;
        if (iVar4 != 0) {
          uRam0000000100fdc1b9 = uStack_160;
          _DAT_100fdc1b1 = uStack_168;
          uRam0000000100fdc1c9 = uStack_150;
          _DAT_100fdc1c1 = uStack_158;
          uRam0000000100fdc1d9 = uStack_140;
          _DAT_100fdc1d1 = uStack_148;
          uRam0000000100fdc1e9 = uStack_130;
          _DAT_100fdc1e1 = uStack_138;
          uRam0000000100fdc179 = uStack_1a0;
          _DAT_100fdc171 = uStack_1a8;
          uRam0000000100fdc189 = uStack_190;
          _DAT_100fdc181 = uStack_198;
          uRam0000000100fdc199 = uStack_180;
          _DAT_100fdc191 = uStack_188;
          uRam0000000100fdc1a9 = uStack_170;
          _DAT_100fdc1a1 = uStack_178;
          uRam0000000100fdc159 = uStack_1c0;
          _DAT_100fdc151 = uStack_1c8;
          uRam0000000100fdc169 = uStack_1b0;
          _DAT_100fdc161 = uStack_1b8;
          DAT_100fdc150 = 1;
          DAT_100fdc11c._4_4_ = (undefined4)uStack_e0;
          DAT_100fdc124._0_4_ = (undefined4)((ulong)uStack_e0 >> 0x20);
          DAT_100fdc114._4_4_ = (undefined4)uStack_e8;
          DAT_100fdc11c._0_4_ = (undefined4)((ulong)uStack_e8 >> 0x20);
          DAT_100fdc12c._4_4_ = (undefined4)uStack_d0;
          DAT_100fdc134._0_4_ = (undefined4)((ulong)uStack_d0 >> 0x20);
          DAT_100fdc124._4_4_ = (undefined4)uStack_d8;
          DAT_100fdc12c._0_4_ = (undefined4)((ulong)uStack_d8 >> 0x20);
          DAT_100fdc13c._4_4_ = (undefined4)uStack_c0;
          DAT_100fdc144._0_4_ = (undefined4)((ulong)uStack_c0 >> 0x20);
          DAT_100fdc134._4_4_ = (undefined4)uStack_c8;
          DAT_100fdc13c._0_4_ = (undefined4)((ulong)uStack_c8 >> 0x20);
          DAT_100fdc144._4_4_ = (undefined4)uStack_b8;
          DAT_100fdc14c = (int)((ulong)uStack_b8 >> 0x20);
          uRam0000000100fdc0e0 = CONCAT44(uStack_11c,iStack_120);
          _DAT_100fdc0d8 = CONCAT62(uStack_126,CONCAT11(cStack_127,CStack_128));
          uRam0000000100fdc0f0 = uStack_110;
          _DAT_100fdc0e8 = uStack_118;
          uRam0000000100fdc100 = uStack_100;
          _DAT_100fdc0f8 = uStack_108;
          uRam0000000100fdc110 = (undefined4)uStack_f0;
          DAT_100fdc114._0_4_ = (undefined4)((ulong)uStack_f0 >> 0x20);
          _DAT_100fdc108 = uStack_f8;
          if (bVar2) {
            DAT_100fdc1f4 = *puVar10;
          }
          else {
            DAT_100fdc1f4 = 0;
          }
          uVar3 = System::CurrentTimeMillis();
          iVar4 = RuntimeSample::Window::BeginAwaitingAck((Window *)&DAT_100fdbcf8,uVar3);
          if (iVar4 == 0) {
            FUN_100065cc4();
          }
          else {
            FUN_100065e2c(this,0);
          }
        }
        lVar6 = 0;
        do {
          *(undefined1 *)((long)&uStack_1c8 + lVar6) = 0;
          lVar6 = lVar6 + 1;
        } while (lVar6 != 0xa0);
      }
    }
  }
  auStack_b0[0] = '\0';
  auStack_b0[1] = '\0';
  auStack_b0[2] = '\0';
  auStack_b0[3] = '\0';
  auStack_b0[4] = '\0';
  auStack_b0[5] = '\0';
  auStack_b0[6] = '\0';
  auStack_b0[7] = '\0';
  auStack_b0[8] = '\0';
  auStack_b0[9] = '\0';
  auStack_b0[10] = '\0';
  auStack_b0[0xb] = '\0';
  auStack_b0[0xc] = '\0';
  auStack_b0[0xd] = '\0';
  auStack_b0[0xe] = '\0';
  auStack_b0[0xf] = '\0';
  auStack_b0[0x10] = '\0';
  auStack_b0[0x11] = '\0';
  auStack_b0[0x12] = '\0';
  auStack_b0[0x13] = '\0';
  auStack_b0[0x14] = '\0';
  auStack_b0[0x15] = '\0';
  auStack_b0[0x16] = '\0';
  auStack_b0[0x17] = '\0';
  auStack_b0[0x18] = '\0';
  auStack_b0[0x19] = '\0';
  auStack_b0[0x1a] = '\0';
  auStack_b0[0x1b] = '\0';
  auStack_b0[0x1c] = '\0';
  auStack_b0[0x1d] = '\0';
  auStack_b0[0x1e] = '\0';
  auStack_b0[0x1f] = '\0';
LAB_1000664ec:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == lStack_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
