// ==== LoadMSK @ 1000a57a4 ====

/* STerrainTile::LoadMSK() */

int __thiscall STerrainTile::LoadMSK(STerrainTile *this)

{
  int iVar1;
  bool bVar2;
  undefined *puVar3;
  uint uVar4;
  int iVar5;
  long *plVar6;
  long lVar7;
  long lVar8;
  void *pvVar9;
  char *pcVar10;
  bool bVar11;
  int iVar12;
  uint uVar13;
  long lVar14;
  char acStack_170 [256];
  long local_70;
  
  puVar3 = PTR_s_instance_100f7db88;
  lVar14 = 0;
  iVar12 = 0;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  bVar11 = true;
  do {
    if ((*(uint *)(this + 0xe8) & (&DAT_100d0a098)[lVar14]) != 0) {
      _sprintf(acStack_170,"world/%s/layers/%04d_%04d_%d.msk");
      plVar6 = (long *)Game::OpenWorldFile(*(Game **)puVar3,acStack_170,true);
      if (plVar6 != (long *)0x0) {
        uVar4 = (**(code **)(*plVar6 + 0x30))();
        lVar7 = (**(code **)(*plVar6 + 0x30))(plVar6);
        lVar8 = (**(code **)(*plVar6 + 0x30))(plVar6);
        if ((lVar7 == 0x4000) && (lVar8 == 0x4000)) {
          iVar12 = 0x80;
          if (0xffff < uVar4) {
            iVar12 = 0x100;
          }
          uVar13 = 7;
          if (0xffff < uVar4) {
            uVar13 = 8;
          }
          if (0x3ffff < uVar4) {
            iVar12 = 0x200;
            uVar13 = 9;
          }
          pvVar9 = operator_new__((ulong)(uint)(iVar12 << (ulong)uVar13));
          *(void **)(this + lVar14 * 8 + 0x90) = pvVar9;
          iVar5 = (**(code **)(*plVar6 + 0x18))
                            (plVar6,pvVar9,(ulong)(uint)(iVar12 << (ulong)uVar13));
          iVar1 = (int)plVar6[1] + -1;
          *(int *)(plVar6 + 1) = iVar1;
          if (iVar1 == 0) {
            (**(code **)(*plVar6 + 0x10))(plVar6);
            (**(code **)(*plVar6 + 8))(plVar6);
          }
          pcVar10 = *(char **)(this + lVar14 * 8 + 0x90);
          if ((uVar4 == 0x4000) && (iVar5 == 0x4000)) {
            LoadMSK(this,(int)lVar14,pcVar10,acStack_170,iVar12);
            pcVar10 = *(char **)(this + lVar14 * 8 + 0x90);
            if (pcVar10 != (char *)0x0) {
LAB_1000a5984:
              operator_delete__(pcVar10);
            }
            *(undefined8 *)(this + lVar14 * 8 + 0x90) = 0;
          }
          else if (pcVar10 != (char *)0x0) goto LAB_1000a5984;
        }
        else {
          System::Println("Rejected iOS terrain mask length: %s (%d).");
          iVar1 = (int)plVar6[1] + -1;
          *(int *)(plVar6 + 1) = iVar1;
          if (iVar1 == 0) {
            (**(code **)(*plVar6 + 0x10))(plVar6);
            (**(code **)(*plVar6 + 8))(plVar6);
          }
        }
      }
    }
    lVar14 = 1;
    bVar2 = !bVar11;
    bVar11 = false;
    if (bVar2) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
        return iVar12;
      }
                    /* WARNING: Subroutine does not return */
      ___stack_chk_fail();
    }
  } while( true );
}
