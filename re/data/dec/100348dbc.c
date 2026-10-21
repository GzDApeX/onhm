// ==== LoadListFromPacket @ 100348dbc ====

/* CLeaderBoard::LoadListFromPacket(INetPacket&) */

void __thiscall CLeaderBoard::LoadListFromPacket(CLeaderBoard *this,INetPacket *param_1)

{
  ulong uVar1;
  ushort uVar2;
  DlgEventBook *this_00;
  CLeaderBoard *pCVar3;
  CLeaderBoard *pCVar4;
  undefined8 uVar5;
  CLeaderBoard *pCVar6;
  CLeaderBoard *pCVar7;
  ulong local_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 local_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 local_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 local_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 local_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 local_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  undefined4 uStack_78;
  undefined8 uStack_74;
  
  if (*(long *)(param_1 + 0x28) != *(long *)(param_1 + 0x18)) {
    local_110 = 0;
    do {
      local_108 = 0;
      uStack_100 = 0;
      local_f8 = 0;
      uStack_e4 = 0;
      uStack_e0 = 0;
      uStack_ec = 0;
      uStack_e8 = 0;
      uStack_d4 = 0;
      uStack_d0 = 0;
      uStack_dc = 0;
      uStack_d8 = 0;
      uStack_c4 = 0;
      uStack_c0 = 0;
      local_cc = 0;
      uStack_c8 = 0;
      uStack_b4 = 0;
      uStack_b0 = 0;
      local_bc = 0;
      uStack_b8 = 0;
      uStack_a4 = 0;
      uStack_a0 = 0;
      local_ac = 0;
      uStack_a8 = 0;
      uStack_94 = 0;
      uStack_90 = 0;
      local_9c = 0;
      uStack_98 = 0;
      uStack_84 = 0;
      uStack_80 = 0;
      local_8c = 0;
      uStack_88 = 0;
      uStack_74 = 0;
      local_7c = 0;
      uStack_78 = 0;
      FUN_100349100(&local_108,param_1);
      pCVar6 = *(CLeaderBoard **)(this + 0x10);
      uVar2 = (ushort)local_108;
      pCVar3 = this + 0x10;
      while (pCVar4 = pCVar3, pCVar7 = pCVar3, pCVar6 != (CLeaderBoard *)0x0) {
        while (pCVar3 = pCVar6, *(ushort *)(pCVar3 + 0x1c) <= (ushort)local_108) {
          if ((ushort)local_108 <= *(ushort *)(pCVar3 + 0x1c)) goto LAB_100348f7c;
          pCVar6 = *(CLeaderBoard **)(pCVar3 + 8);
          if (*(CLeaderBoard **)(pCVar3 + 8) == (CLeaderBoard *)0x0) {
            pCVar7 = pCVar3 + 8;
            pCVar4 = pCVar3;
            goto LAB_100348f08;
          }
        }
        pCVar6 = *(CLeaderBoard **)pCVar3;
      }
LAB_100348f08:
      pCVar3 = operator_new(0xc0);
      *(ushort *)(pCVar3 + 0x1c) = uVar2;
      *(undefined8 *)(pCVar3 + 0x28) = 0;
      *(undefined8 *)(pCVar3 + 0x30) = 0;
      *(undefined8 *)(pCVar3 + 0x20) = 0;
      *(undefined8 *)(pCVar3 + 0x44) = 0;
      *(undefined8 *)(pCVar3 + 0x3c) = 0;
      *(undefined8 *)(pCVar3 + 0x54) = 0;
      *(undefined8 *)(pCVar3 + 0x4c) = 0;
      *(undefined8 *)(pCVar3 + 100) = 0;
      *(undefined8 *)(pCVar3 + 0x5c) = 0;
      *(undefined8 *)(pCVar3 + 0x74) = 0;
      *(undefined8 *)(pCVar3 + 0x6c) = 0;
      *(undefined8 *)(pCVar3 + 0x84) = 0;
      *(undefined8 *)(pCVar3 + 0x7c) = 0;
      *(undefined8 *)(pCVar3 + 0x94) = 0;
      *(undefined8 *)(pCVar3 + 0x8c) = 0;
      *(undefined8 *)(pCVar3 + 0xa4) = 0;
      *(undefined8 *)(pCVar3 + 0x9c) = 0;
      *(undefined8 *)(pCVar3 + 0xb4) = 0;
      *(undefined8 *)(pCVar3 + 0xac) = 0;
      *(undefined8 *)pCVar3 = 0;
      *(undefined8 *)(pCVar3 + 8) = 0;
      *(CLeaderBoard **)(pCVar3 + 0x10) = pCVar4;
      *(CLeaderBoard **)pCVar7 = pCVar3;
      if (**(long **)(this + 8) != 0) {
        *(long *)(this + 8) = **(long **)(this + 8);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x10),pCVar3);
      *(long *)(this + 0x18) = *(long *)(this + 0x18) + 1;
LAB_100348f7c:
      *(ulong *)(pCVar3 + 0x68) = CONCAT44(local_bc,uStack_c0);
      *(ulong *)(pCVar3 + 0x60) = CONCAT44(uStack_c4,uStack_c8);
      *(ulong *)(pCVar3 + 0x78) = CONCAT44(local_ac,uStack_b0);
      *(ulong *)(pCVar3 + 0x70) = CONCAT44(uStack_b4,uStack_b8);
      *(ulong *)(pCVar3 + 0x48) = CONCAT44(uStack_dc,uStack_e0);
      *(ulong *)(pCVar3 + 0x40) = CONCAT44(uStack_e4,uStack_e8);
      *(ulong *)(pCVar3 + 0x58) = CONCAT44(local_cc,uStack_d0);
      *(ulong *)(pCVar3 + 0x50) = CONCAT44(uStack_d4,uStack_d8);
      *(undefined8 *)(pCVar3 + 0xb4) = uStack_74;
      *(ulong *)(pCVar3 + 0xac) = CONCAT44(uStack_78,local_7c);
      *(ulong *)(pCVar3 + 0x98) = CONCAT44(local_8c,uStack_90);
      *(ulong *)(pCVar3 + 0x90) = CONCAT44(uStack_94,uStack_98);
      *(ulong *)(pCVar3 + 0xa8) = CONCAT44(local_7c,uStack_80);
      *(ulong *)(pCVar3 + 0xa0) = CONCAT44(uStack_84,uStack_88);
      *(ulong *)(pCVar3 + 0x88) = CONCAT44(local_9c,uStack_a0);
      *(ulong *)(pCVar3 + 0x80) = CONCAT44(uStack_a4,uStack_a8);
      *(undefined8 *)(pCVar3 + 0x28) = uStack_100;
      *(undefined8 *)(pCVar3 + 0x20) = local_108;
      *(ulong *)(pCVar3 + 0x38) = CONCAT44(uStack_ec,uStack_f0);
      *(undefined8 *)(pCVar3 + 0x30) = local_f8;
      uVar1 = *(long *)(param_1 + 0x18) + 4;
      if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
        local_110 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      pCVar3 = *(CLeaderBoard **)(this + 0x70);
      uVar2 = (ushort)local_108;
      pCVar6 = this + 0x70;
      while (pCVar7 = pCVar6, pCVar3 != (CLeaderBoard *)0x0) {
        while (pCVar4 = pCVar3, pCVar6 = pCVar4, *(ushort *)(pCVar4 + 0x20) <= (ushort)local_108) {
          if ((ushort)local_108 <= *(ushort *)(pCVar4 + 0x20)) goto LAB_100349074;
          pCVar3 = *(CLeaderBoard **)(pCVar4 + 8);
          if (*(CLeaderBoard **)(pCVar4 + 8) == (CLeaderBoard *)0x0) {
            pCVar7 = pCVar4 + 8;
            goto LAB_100349028;
          }
        }
        pCVar3 = *(CLeaderBoard **)pCVar4;
      }
LAB_100349028:
      pCVar4 = operator_new(0x30);
      *(ushort *)(pCVar4 + 0x20) = uVar2;
      *(undefined8 *)(pCVar4 + 0x28) = 0;
      *(undefined8 *)pCVar4 = 0;
      *(undefined8 *)(pCVar4 + 8) = 0;
      *(CLeaderBoard **)(pCVar4 + 0x10) = pCVar6;
      *(CLeaderBoard **)pCVar7 = pCVar4;
      if (**(long **)(this + 0x68) != 0) {
        *(long *)(this + 0x68) = **(long **)(this + 0x68);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x70),pCVar4);
      *(long *)(this + 0x78) = *(long *)(this + 0x78) + 1;
LAB_100349074:
      *(ulong *)(pCVar4 + 0x28) = local_110;
      uVar5 = gameswf::tu_timer::get_systime();
      pCVar3 = *(CLeaderBoard **)(this + 0x58);
      uVar2 = (ushort)local_108;
      pCVar6 = this + 0x58;
      while (pCVar7 = pCVar6, pCVar3 != (CLeaderBoard *)0x0) {
        while (pCVar4 = pCVar3, *(ushort *)(pCVar4 + 0x20) <= (ushort)local_108) {
          if ((ushort)local_108 <= *(ushort *)(pCVar4 + 0x20)) goto LAB_100348e68;
          pCVar3 = *(CLeaderBoard **)(pCVar4 + 8);
          if (*(CLeaderBoard **)(pCVar4 + 8) == (CLeaderBoard *)0x0) {
            pCVar6 = pCVar4 + 8;
            pCVar7 = pCVar4;
            goto LAB_1003490cc;
          }
        }
        pCVar6 = pCVar4;
        pCVar3 = *(CLeaderBoard **)pCVar4;
      }
LAB_1003490cc:
      pCVar4 = operator_new(0x30);
      *(ushort *)(pCVar4 + 0x20) = uVar2;
      *(undefined8 *)(pCVar4 + 0x28) = 0;
      *(undefined8 *)pCVar4 = 0;
      *(undefined8 *)(pCVar4 + 8) = 0;
      *(CLeaderBoard **)(pCVar4 + 0x10) = pCVar7;
      *(CLeaderBoard **)pCVar6 = pCVar4;
      if (**(long **)(this + 0x50) != 0) {
        *(long *)(this + 0x50) = **(long **)(this + 0x50);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x58),pCVar4);
      *(long *)(this + 0x60) = *(long *)(this + 0x60) + 1;
LAB_100348e68:
      *(undefined8 *)(pCVar4 + 0x28) = uVar5;
      CGameSession::SendLeaderboardGetInfo
                (*(CGameSession **)PTR_s_instance_100f7da70,(ushort)local_108);
    } while (*(long *)(param_1 + 0x28) != *(long *)(param_1 + 0x18));
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (this_00 = *(DlgEventBook **)(*(long *)PTR_s_instance_100f7db78 + 0x5c8),
     this_00 != (DlgEventBook *)0x0)) {
    DlgEventBook::OnEventListUpdate(this_00);
  }
  return;
}
