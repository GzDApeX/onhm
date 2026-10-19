// ==== SetMateValue @ 100307ad0 ====

/* WARNING: Heritage AFTER dead removal. Example location: x0 : 0x000100307e04 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* DlgTeam::SetMateValue(gameswf::character*, unsigned long long, int, int, bool) */

void __thiscall
DlgTeam::SetMateValue
          (DlgTeam *this,character *param_1,ulonglong param_2,int param_3,int param_4,bool param_5)

{
  long *plVar1;
  char cVar2;
  undefined8 uVar3;
  undefined *puVar4;
  long *plVar5;
  bool bVar6;
  undefined8 uVar7;
  character *pcVar8;
  character *pcVar9;
  character *pcVar10;
  character *pcVar11;
  long lVar12;
  float *pfVar13;
  undefined8 *puVar14;
  int iVar15;
  ulong uVar16;
  long *plVar17;
  long *plVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  
  puVar4 = PTR_s_instance_100f7db78;
  if (param_1[0x103] == (character)0x1) {
    uVar7 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"name",param_1);
    pcVar8 = (character *)RenderFX::Find(*(RenderFX **)(*(long *)puVar4 + 0x28),"hp",param_1);
    pcVar9 = (character *)RenderFX::Find(*(RenderFX **)(*(long *)puVar4 + 0x28),"mp",param_1);
    pcVar10 = (character *)RenderFX::Find(*(RenderFX **)(*(long *)puVar4 + 0x28),"rage",param_1);
    pcVar11 = (character *)RenderFX::Find(*(RenderFX **)(*(long *)puVar4 + 0x28),"power",param_1);
    if (pcVar9 != (character *)0x0) {
      pcVar9[0x103] = (character)0x0;
    }
    if (pcVar10 != (character *)0x0) {
      pcVar10[0x103] = (character)0x0;
    }
    if (pcVar11 != (character *)0x0) {
      pcVar11[0x103] = (character)0x0;
    }
    lVar12 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    lVar12 = *(long *)(lVar12 + 0x8918);
    plVar17 = *(long **)(lVar12 + 0x30);
    plVar1 = (long *)(lVar12 + 0x38);
    if (plVar17 == plVar1) {
      uVar16 = 1;
    }
    else {
      iVar15 = 0;
      do {
        if (plVar17[4] == param_2) break;
        plVar18 = plVar17;
        plVar5 = (long *)plVar17[1];
        if ((long *)plVar17[1] == (long *)0x0) {
          do {
            plVar17 = (long *)plVar18[2];
            bVar6 = plVar18 != (long *)*plVar17;
            plVar18 = plVar17;
          } while (bVar6);
        }
        else {
          do {
            plVar17 = plVar5;
            plVar5 = (long *)*plVar17;
          } while ((long *)*plVar17 != (long *)0x0);
        }
        iVar15 = iVar15 + 1;
      } while (plVar17 != plVar1);
      uVar16 = (ulong)(iVar15 + 1);
    }
    for (plVar17 = (long *)*plVar1; plVar18 = plVar1, plVar17 != (long *)0x0;
        plVar17 = (long *)*plVar17) {
      while ((ulong)plVar17[4] <= param_2) {
        plVar18 = plVar17;
        if ((param_2 <= (ulong)plVar17[4]) ||
           (plVar17 = (long *)plVar17[1], plVar18 = plVar1, plVar17 == (long *)0x0))
        goto LAB_100307c8c;
      }
    }
LAB_100307c8c:
    plVar17 = plVar18 + 9;
    if (*(char *)((long)plVar18 + 0x5f) < '\0') {
      plVar17 = (long *)*plVar17;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)puVar4 + 8),uVar7,plVar17,
               *(undefined4 *)((long)&DAT_100fedef8 + uVar16 * 4),1);
    for (plVar17 = (long *)*plVar1; plVar18 = plVar1, plVar17 != (long *)0x0;
        plVar17 = (long *)*plVar17) {
      while ((ulong)plVar17[4] <= param_2) {
        plVar18 = plVar17;
        if ((param_2 <= (ulong)plVar17[4]) ||
           (plVar17 = (long *)plVar17[1], plVar18 = plVar1, plVar17 == (long *)0x0))
        goto joined_r0x000100307eb4;
      }
    }
joined_r0x000100307eb4:
    if (param_5) {
      cVar2 = *(char *)((long)plVar18 + 0x61);
      RenderFX::Find(*(RenderFX **)(*(long *)puVar4 + 0x28),"btnspeakingicon",param_1);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar4 + 0x28),pcVar8,
                          0x32 - (int)(((float)param_3 / 100.0) * 50.0 + 0.5),false);
      if ((cVar2 != '\x01') && (pcVar10 = pcVar11, cVar2 != '\x03')) {
        pcVar10 = pcVar9;
      }
      if (pcVar10 != (character *)0x0) {
        pcVar9 = pcVar10;
      }
      pcVar9[0x103] = (character)0x1;
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar4 + 0x28),pcVar9,
                          0x32 - (int)(((float)param_4 / 100.0) * 50.0 + 0.5),false);
    }
    if (param_2 == *(ulonglong *)(lVar12 + 8)) {
      pfVar13 = (float *)gameswf::character::get_world_matrix(param_1);
      fVar21 = *pfVar13;
      fVar22 = pfVar13[1];
      fVar23 = pfVar13[3];
      fVar24 = pfVar13[4];
      fVar19 = pfVar13[2] + fVar22 * -200.0 + fVar21 * 1480.0;
      if (3.4028235e+38 < ABS(fVar19)) {
        fVar19 = 0.0;
      }
      fVar20 = pfVar13[5] + fVar24 * -200.0 + fVar23 * 1480.0;
      if (3.4028235e+38 < ABS(fVar20)) {
        fVar20 = 0.0;
      }
      lVar12 = *(long *)(this + 0x270);
      *(undefined1 *)(lVar12 + 0x103) = 1;
      puVar14 = *(undefined8 **)(lVar12 + 0xb8);
      if (puVar14 == (undefined8 *)0x0) {
        puVar14 = operator_new(0,0);
        uVar3 = _UNK_100d11bd8;
        uVar7 = _DAT_100d11bd0;
        puVar14[1] = _UNK_100d11bd8;
        *puVar14 = uVar7;
        puVar14[3] = uVar3;
        puVar14[2] = uVar7;
        *(undefined8 *)((long)puVar14 + 0x2c) = 0;
        *(undefined8 *)((long)puVar14 + 0x24) = 0;
        *(undefined8 *)((long)puVar14 + 0x34) = 0;
        *(undefined4 *)(puVar14 + 4) = 0x3f800000;
        *(undefined4 *)(puVar14 + 6) = 0x3f800000;
        puVar14[8] = 0;
        puVar14[9] = 0;
        *(undefined1 *)(puVar14 + 10) = 0;
        puVar14[0xc] = 0;
        puVar14[0xd] = 0;
        puVar14[0xb] = 0;
        *(undefined8 **)(lVar12 + 0xb8) = puVar14;
      }
      *(float *)(puVar14 + 4) = fVar21;
      *(float *)((long)puVar14 + 0x24) = fVar22;
      *(float *)(puVar14 + 5) = fVar19;
      *(float *)((long)puVar14 + 0x2c) = fVar23;
      *(float *)(puVar14 + 6) = fVar24;
      *(float *)((long)puVar14 + 0x34) = fVar20;
      *(long *)(lVar12 + 0xa8) = *(long *)(lVar12 + 0xb8) + 0x20;
      *(undefined1 *)(lVar12 + 0x101) = 1;
    }
  }
  return;
}
