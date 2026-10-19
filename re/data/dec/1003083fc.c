// ==== UpdateTeamMate @ 1003083fc ====

/* WARNING: Heritage AFTER dead removal. Example location: x0 : 0x000100308558 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* DlgTeam::UpdateTeamMate() */

void __thiscall DlgTeam::UpdateTeamMate(DlgTeam *this)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  long *plVar4;
  bool bVar5;
  long lVar6;
  long lVar7;
  undefined8 *puVar8;
  ulonglong uVar9;
  uint uVar10;
  uint uVar11;
  long lVar12;
  long *plVar13;
  long *plVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  
  puVar3 = PTR_s_instance_100f7dbe0;
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar12 = *(long *)(lVar6 + 0x8918);
  if (lVar12 != 0) {
    *(undefined1 *)(*(long *)(this + 0x280) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 0;
    plVar13 = *(long **)(lVar12 + 0x30);
    while (plVar13 != (long *)(lVar12 + 0x38)) {
      lVar7 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,plVar13[4]);
      if (lVar7 == 0) {
        uVar9 = plVar13[4];
        uVar10 = (uint)*(byte *)((long)plVar13 + 0x6b);
        uVar11 = (uint)*(byte *)((long)plVar13 + 0x6c);
      }
      else {
        lVar7 = *(long *)(lVar7 + 0x18);
        fVar15 = (float)NEON_ucvtf(*(undefined4 *)(lVar7 + 0x1c));
        fVar16 = (float)NEON_ucvtf(*(undefined4 *)(lVar7 + 0x20));
        fVar17 = (float)NEON_ucvtf(*(undefined4 *)(lVar7 + 0x28));
        fVar18 = (float)NEON_ucvtf(*(undefined4 *)(lVar7 + 0x2c));
        uVar10 = (uint)((fVar15 / fVar16) * 100.0);
        uVar9 = plVar13[4];
        uVar11 = (uint)((fVar17 / fVar18) * 100.0);
      }
      SetTeamMate(this,uVar9,uVar10,uVar11,*(char *)((long)plVar13 + 0x6d) == '\x01');
      plVar4 = (long *)plVar13[1];
      plVar14 = plVar13;
      if ((long *)plVar13[1] == (long *)0x0) {
        do {
          plVar13 = (long *)plVar14[2];
          bVar5 = plVar14 != (long *)*plVar13;
          plVar14 = plVar13;
        } while (bVar5);
      }
      else {
        do {
          plVar13 = plVar4;
          plVar4 = (long *)*plVar13;
        } while ((long *)*plVar13 != (long *)0x0);
      }
    }
    if (*(long *)(lVar6 + 8) == *(long *)(lVar12 + 8)) {
      lVar6 = *(long *)(this + 0x270);
      *(undefined1 *)(lVar6 + 0x103) = 1;
      puVar8 = *(undefined8 **)(lVar6 + 0xb8);
      if (puVar8 == (undefined8 *)0x0) {
        puVar8 = operator_new(0,0);
        uVar2 = _UNK_100d11bd8;
        uVar1 = _DAT_100d11bd0;
        puVar8[1] = _UNK_100d11bd8;
        *puVar8 = uVar1;
        puVar8[3] = uVar2;
        puVar8[2] = uVar1;
        *(undefined8 *)((long)puVar8 + 0x2c) = 0;
        *(undefined8 *)((long)puVar8 + 0x24) = 0;
        *(undefined8 *)((long)puVar8 + 0x34) = 0;
        *(undefined4 *)(puVar8 + 4) = 0x3f800000;
        *(undefined4 *)(puVar8 + 6) = 0x3f800000;
        puVar8[8] = 0;
        puVar8[9] = 0;
        *(undefined1 *)(puVar8 + 10) = 0;
        puVar8[0xc] = 0;
        puVar8[0xd] = 0;
        puVar8[0xb] = 0;
        *(undefined8 **)(lVar6 + 0xb8) = puVar8;
      }
      uVar1 = _DAT_100d14170;
      puVar8[5] = _UNK_100d14178;
      puVar8[4] = uVar1;
      puVar8[6] = DAT_100d14190;
      *(long *)(lVar6 + 0xa8) = *(long *)(lVar6 + 0xb8) + 0x20;
      *(undefined1 *)(lVar6 + 0x101) = 1;
    }
  }
  return;
}
