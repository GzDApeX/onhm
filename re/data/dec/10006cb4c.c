// ==== HandleTalentIndicatorState @ 10006cb4c ====

/* CGameSession::HandleTalentIndicatorState(INetPacket&) */

void __thiscall CGameSession::HandleTalentIndicatorState(CGameSession *this,INetPacket *param_1)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  undefined4 uVar7;
  uint uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  uint uVar12;
  byte bVar13;
  uint uVar14;
  uint uVar15;
  ulong uVar16;
  long lVar17;
  uint uVar18;
  ulong uVar19;
  uint uVar20;
  
  uVar16 = *(ulong *)(param_1 + 0x28);
  uVar19 = *(ulong *)(param_1 + 0x18);
  if (uVar16 - uVar19 != 0x2c) {
    return;
  }
  uVar10 = uVar19 + 1;
  if (uVar16 < uVar10) {
    bVar5 = false;
    bVar4 = uVar16 < uVar10;
    uVar9 = uVar10;
    uVar10 = uVar19;
    if (bVar4) goto LAB_10006cc2c;
LAB_10006cb7c:
    bVar13 = *(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar9;
    uVar19 = uVar9 + 1;
    uVar11 = uVar19;
    uVar10 = uVar9;
    if (uVar16 < uVar19) goto LAB_10006cc3c;
LAB_10006cb98:
    uVar12 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar19 = uVar11 + 1;
    uVar10 = uVar11;
    if (uVar16 < uVar19) goto LAB_10006cc4c;
LAB_10006cbb4:
    uVar14 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar19;
    uVar9 = uVar19 + 1;
    uVar11 = uVar9;
    uVar10 = uVar19;
    if (uVar16 < uVar9) goto LAB_10006cc5c;
LAB_10006cbd0:
    uVar15 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar9 = uVar11 + 1;
    uVar10 = uVar11;
    if (uVar16 < uVar9) goto LAB_10006cc6c;
LAB_10006cbec:
    cVar2 = *(char *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar9;
    bVar4 = cVar2 == '\0';
    uVar10 = uVar9;
  }
  else {
    cVar2 = *(char *)(*(long *)(param_1 + 0x10) + uVar19);
    *(ulong *)(param_1 + 0x18) = uVar10;
    bVar5 = cVar2 == '\x01';
    uVar9 = uVar19 + 2;
    if (uVar9 <= uVar16) goto LAB_10006cb7c;
LAB_10006cc2c:
    bVar13 = 0;
    uVar19 = uVar9;
    uVar11 = uVar9;
    if (uVar9 <= uVar16) goto LAB_10006cb98;
LAB_10006cc3c:
    uVar12 = 0;
    if (uVar19 <= uVar16) goto LAB_10006cbb4;
LAB_10006cc4c:
    uVar14 = 0;
    uVar9 = uVar19;
    uVar11 = uVar19;
    if (uVar19 <= uVar16) goto LAB_10006cbd0;
LAB_10006cc5c:
    uVar15 = 0;
    if (uVar9 <= uVar16) goto LAB_10006cbec;
LAB_10006cc6c:
    bVar4 = true;
  }
  uVar19 = uVar10 + 2;
  if (uVar16 < uVar19) {
    bVar6 = true;
    uVar19 = uVar10;
  }
  else {
    sVar3 = *(short *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar19;
    bVar6 = sVar3 == 0;
  }
  uVar10 = uVar19 + 8;
  if (uVar16 < uVar10) {
    lVar17 = 0;
    uVar10 = uVar19;
  }
  else {
    lVar17 = *(long *)(*(long *)(param_1 + 0x10) + uVar19);
    *(ulong *)(param_1 + 0x18) = uVar10;
  }
  uVar19 = uVar10 + 4;
  if (uVar16 < uVar19) {
    uVar18 = 0;
    bVar1 = uVar16 < uVar19;
    uVar9 = uVar19;
    uVar19 = uVar10;
    if (bVar1) goto LAB_10006cd28;
LAB_10006ccdc:
    uVar20 = *(uint *)(*(long *)(param_1 + 0x10) + uVar19);
    *(ulong *)(param_1 + 0x18) = uVar9;
    uVar10 = uVar9 + 4;
    uVar19 = uVar9;
    if (uVar16 < uVar9 + 4) goto LAB_10006cd38;
LAB_10006ccf8:
    uVar8 = *(uint *)(*(long *)(param_1 + 0x10) + uVar19);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar19 = uVar10;
  }
  else {
    uVar18 = *(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar19;
    uVar9 = uVar10 + 8;
    if (uVar9 <= uVar16) goto LAB_10006ccdc;
LAB_10006cd28:
    uVar20 = 0;
    uVar10 = uVar9;
    if (uVar9 <= uVar16) goto LAB_10006ccf8;
LAB_10006cd38:
    uVar8 = 0;
  }
  uVar10 = uVar19 + 8;
  if (uVar16 < uVar10) {
    uVar11 = 0;
    bVar1 = uVar16 < uVar10;
    uVar9 = uVar10;
    uVar10 = uVar19;
    if (bVar1) goto LAB_10006cd88;
LAB_10006cd58:
    uVar16 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar9;
  }
  else {
    uVar11 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar19);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar9 = uVar19 + 0x10;
    if (uVar9 <= uVar16) goto LAB_10006cd58;
LAB_10006cd88:
    uVar16 = 0;
  }
  if (!bVar5) {
    return;
  }
  if (!(bool)(bVar13 < 2 & bVar4 & bVar6)) {
    return;
  }
  if (uVar18 == 0) {
    return;
  }
  if (4 < uVar12) {
    return;
  }
  if (2 < uVar14) {
    return;
  }
  if (3 < uVar15) {
    return;
  }
  if (uVar15 == 2) {
    if ((uVar12 & 5) != 1 && uVar12 != 4) {
      return;
    }
    if (uVar14 != 1) {
      return;
    }
LAB_10006ce1c:
    if (uVar8 != 0) {
      return;
    }
    if (uVar16 != 0) {
      return;
    }
  }
  else {
    if (uVar15 == 1) {
      bVar5 = (uVar12 == 4 || (uVar12 & 5) == 1) && uVar14 == 1;
    }
    else {
      if (uVar15 == 0) {
        if (uVar14 != 0 || uVar12 != 0) {
          return;
        }
        goto LAB_10006ce1c;
      }
      bVar5 = false;
    }
    if (((uVar15 != 3 || uVar12 != 2) || uVar14 != 2) && (!bVar5)) {
      return;
    }
    if (uVar20 == 0) {
      return;
    }
    if (uVar20 < uVar8) {
      return;
    }
    if (uVar16 < uVar11) {
      return;
    }
    if (uVar16 - uVar11 != (ulong)uVar8) {
      return;
    }
  }
  if (bVar13 == 0) {
    if ((this[0x608] == (CGameSession)0x0) || (lVar17 != *(long *)(this + 0x618)))
    goto LAB_10006ce9c;
  }
  else {
    if (this[0x608] == (CGameSession)0x0) {
      return;
    }
    if (lVar17 != *(long *)(this + 0x618)) {
      return;
    }
  }
  if (uVar18 <= *(uint *)(this + 0x620)) {
    return;
  }
LAB_10006ce9c:
  this[0x608] = (CGameSession)0x1;
  *(uint *)(this + 0x60c) = uVar12;
  *(uint *)(this + 0x610) = uVar14;
  *(uint *)(this + 0x614) = uVar15;
  *(long *)(this + 0x618) = lVar17;
  *(uint *)(this + 0x620) = uVar18;
  *(uint *)(this + 0x624) = uVar20;
  *(uint *)(this + 0x628) = uVar8;
  uVar7 = glitch::os::Timer::getRealTime();
  *(undefined4 *)(this + 0x62c) = uVar7;
  return;
}
