// ==== LoadFromPacketBidSuccess @ 100189eb4 ====

/* WARNING: Type propagation algorithm not settling */
/* CBlackMarketData::LoadFromPacketBidSuccess(INetPacket&) */

undefined1 CBlackMarketData::LoadFromPacketBidSuccess(INetPacket *param_1)

{
  bool bVar1;
  long lVar2;
  size_t sVar3;
  long in_x1;
  size_t in_x2;
  char cVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  char *pcVar8;
  ulong uVar9;
  ulong uVar10;
  undefined1 uVar11;
  undefined8 *******pppppppuVar12;
  char *pcVar13;
  char cVar14;
  uint unaff_w26;
  undefined8 *******local_88;
  size_t sStack_80;
  undefined4 local_78;
  undefined3 uStack_74;
  char local_71;
  undefined8 *******local_70;
  size_t sStack_68;
  undefined8 local_60;
  undefined4 local_58;
  undefined3 uStack_54;
  
  uVar5 = *(ulong *)(in_x1 + 0x18);
  uVar10 = uVar5 + 1;
  uVar9 = *(ulong *)(in_x1 + 0x28);
  if (uVar9 < uVar10) {
    cVar14 = '\0';
    uVar7 = uVar5;
    uVar6 = uVar5;
    if (uVar9 < uVar10) goto LAB_100189f28;
LAB_100189ef8:
    uVar7 = uVar10;
    uVar11 = *(undefined1 *)(*(long *)(in_x1 + 0x10) + uVar6);
    *(ulong *)(in_x1 + 0x18) = uVar7;
  }
  else {
    cVar14 = *(char *)(*(long *)(in_x1 + 0x10) + uVar5);
    *(ulong *)(in_x1 + 0x18) = uVar10;
    uVar7 = uVar10;
    uVar6 = uVar10;
    uVar10 = uVar5 + 2;
    if (uVar5 + 2 <= uVar9) goto LAB_100189ef8;
LAB_100189f28:
    uVar11 = 0;
  }
  uVar10 = uVar7 + 4;
  if (uVar10 <= uVar9) {
    unaff_w26 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar10;
    uVar7 = uVar10;
  }
  if (uVar7 + 1 <= uVar9) {
    uVar10 = (ulong)*(byte *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar7 + 1;
  }
  pcVar8 = *(char **)(param_1 + 0x48);
  for (pcVar13 = *(char **)(param_1 + 0x40); pcVar13 != pcVar8; pcVar13 = pcVar13 + 0x20) {
    if (cVar14 == *pcVar13) {
      *(uint *)(pcVar13 + 0x14) = unaff_w26;
    }
  }
  pppppppuVar12 = (undefined8 *******)0x2a2a2a2a2a;
  if (((uVar10 & 1) == 0) &&
     (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar2 != 0)) {
    pcVar13 = (char *)(lVar2 + 0x1d8);
    if (*(char *)(lVar2 + 0x1ef) < '\0') {
      pcVar13 = *(char **)pcVar13;
    }
    sVar3 = _strlen(pcVar13);
    if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar3 < 0x17) {
      local_60 = CONCAT17((char)sVar3,(undefined7)local_60);
      pppppppuVar12 = &local_70;
    }
    else {
      uVar10 = (sVar3 & 0x7ffffffffffffff8) + 8;
      uVar5 = 0x19;
      if (uVar10 != 0x18) {
        uVar5 = uVar10;
      }
      pppppppuVar12 = operator_new(uVar5);
      local_60 = uVar5 | 0x8000000000000000;
      local_70 = pppppppuVar12;
      sStack_68 = sVar3;
    }
    _memmove(pppppppuVar12,pcVar13,sVar3);
    *(undefined1 *)((long)pppppppuVar12 + sVar3) = 0;
    pppppppuVar12 = local_70;
    uStack_54 = (undefined3)(local_60 >> 0x20);
    in_x2 = sStack_68;
    cVar4 = local_60._7_1_;
    local_58 = (undefined4)local_60;
    if ((long)local_60 < 0) {
      FUN_10000f614(&local_88,local_70);
      bVar1 = true;
      goto LAB_10018a070;
    }
  }
  else {
    cVar4 = '\x05';
  }
  bVar1 = false;
  local_78 = local_58;
  uStack_74 = uStack_54;
  local_88 = pppppppuVar12;
  sStack_80 = in_x2;
  local_71 = cVar4;
LAB_10018a070:
  pcVar8 = *(char **)(param_1 + 0x10);
  for (pcVar13 = *(char **)(param_1 + 8); pcVar13 != pcVar8; pcVar13 = pcVar13 + 0x30) {
    if ((cVar14 == *pcVar13) && (*(uint *)(pcVar13 + 0x14) <= unaff_w26)) {
      *(uint *)(pcVar13 + 0x14) = unaff_w26;
      std::string::operator=((string *)(pcVar13 + 0x18),(string *)&local_88);
      pcVar8 = *(char **)(param_1 + 0x10);
    }
  }
  pcVar8 = *(char **)(param_1 + 0x28);
  for (pcVar13 = *(char **)(param_1 + 0x20); pcVar13 != pcVar8; pcVar13 = pcVar13 + 0x30) {
    if ((cVar14 == *pcVar13) && (*(uint *)(pcVar13 + 0x14) <= unaff_w26)) {
      *(uint *)(pcVar13 + 0x14) = unaff_w26;
      std::string::operator=((string *)(pcVar13 + 0x18),(string *)&local_88);
      pcVar8 = *(char **)(param_1 + 0x28);
    }
  }
  if (local_71 < '\0') {
    operator_delete(local_88);
  }
  if (bVar1) {
    operator_delete(pppppppuVar12);
  }
  return uVar11;
}
