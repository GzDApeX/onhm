// ==== _updateMakeDetailText @ 1001de958 ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ProductsGroup::_updateMakeDetailText() */

void __thiscall ProductsGroup::_updateMakeDetailText(ProductsGroup *this)

{
  ProductsGroup PVar1;
  ulong uVar2;
  long lVar3;
  ulong uVar4;
  uint uVar5;
  char cVar6;
  undefined *puVar7;
  bool bVar8;
  int iVar9;
  undefined8 uVar10;
  Hero *this_00;
  CTableCache *pCVar11;
  char *pcVar12;
  size_t sVar13;
  undefined8 *******pppppppuVar14;
  long lVar15;
  int iVar16;
  int iVar17;
  undefined8 uVar18;
  long lVar19;
  uint *puVar20;
  undefined8 *******local_2e8;
  size_t sStack_2e0;
  undefined8 local_2d8;
  ItemPrototype aIStack_2d0 [392];
  void *local_148;
  char local_131;
  void *local_120;
  char local_109;
  uint local_e8;
  void *local_e0;
  char local_c9;
  void *local_b8;
  char local_a1;
  void *local_a0;
  void *local_98;
  
  puVar7 = PTR_s_instance_100f7db78;
  lVar19 = *(long *)PTR_s_instance_100f7db78;
  uVar18 = *(undefined8 *)(this + 0x40);
  uVar10 = CStringManager::GetString(0x28e);
  BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar19 + 8),uVar18,uVar10,DAT_100fe5e30,1);
  lVar19 = *(long *)(this + 0xf0);
  iVar9 = *(int *)(lVar19 + 0x10);
  if (-1 < iVar9) {
    cVar6 = *(char *)(lVar19 + 8);
    lVar3 = 0x30;
    if (cVar6 == '\0') {
      lVar3 = 0x60;
    }
    uVar5 = *(uint *)(lVar19 + 0xc);
    if (uVar5 == 0) {
      lVar3 = 0x18;
      if (cVar6 == '\0') {
        lVar3 = 0x48;
      }
      lVar15 = *(long *)(lVar19 + lVar3);
      iVar16 = (int)((ulong)(((long *)(lVar19 + lVar3))[1] - lVar15) >> 3);
      if (iVar16 <= iVar9) {
        return;
      }
      iVar17 = 0;
    }
    else {
      if ((int)uVar5 < 1) {
        return;
      }
      lVar15 = *(long *)(lVar19 + lVar3);
      if ((int)((ulong)(((long *)(lVar19 + lVar3))[1] - lVar15) >> 3) < (int)uVar5) {
        return;
      }
      lVar15 = lVar15 + (ulong)uVar5 * 8;
      if (*(int *)(lVar15 + -4) <= iVar9) {
        return;
      }
      iVar17 = *(int *)(lVar15 + -8);
      if (iVar17 < 0) {
        return;
      }
      lVar3 = 0x18;
      if (cVar6 == '\0') {
        lVar3 = 0x48;
      }
      lVar15 = *(long *)(lVar19 + lVar3);
      iVar16 = (int)((ulong)(((long *)(lVar19 + lVar3))[1] - lVar15) >> 3);
    }
    if ((iVar17 + iVar9 < iVar16) &&
       (puVar20 = *(uint **)(lVar15 + (ulong)(uint)(iVar17 + iVar9) * 8), puVar20 != (uint *)0x0)) {
      bVar8 = puVar20[3] == 0;
      PVar1 = (ProductsGroup)!bVar8;
      lVar19 = *(long *)puVar7;
      uVar10 = *(undefined8 *)(this + 0x48);
      iVar9 = 0x28c;
      if (bVar8) {
        iVar9 = 0x28d;
      }
      uVar18 = CStringManager::GetString(iVar9);
      BaseMenu::SetSWFTextLengthProtect((BaseMenu *)(lVar19 + 8),uVar10,uVar18,DAT_100fe5e30,1);
      lVar19 = *(long *)(this + 0xa0);
      *(ProductsGroup *)(*(long *)(this + 0x98) + 0x103) = PVar1;
      *(ProductsGroup *)(lVar19 + 0x103) = PVar1;
      lVar19 = *(long *)(this + 0xb0);
      *(bool *)(*(long *)(this + 0xa8) + 0x103) = bVar8;
      *(bool *)(lVar19 + 0x103) = bVar8;
      this[0xd8] = PVar1;
      this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if ((((this_00 != (Hero *)0x0) &&
           (lVar19 = Hero::GetSpellProto(this_00,*puVar20), lVar19 != 0)) &&
          (lVar19 = *(long *)(lVar19 + 0x110), lVar19 != 0)) && (*(int *)(lVar19 + 0xac) != 0)) {
        ItemPrototype::ItemPrototype(aIStack_2d0);
        pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
        iVar9 = (**(code **)(*(long *)pCVar11 + 0x18))
                          (pCVar11,*(undefined4 *)(lVar19 + 0xac),aIStack_2d0);
        if (iVar9 != 0) {
          if ((*(uint *)(*(long *)(this_00 + 0x18) + 0x134) < local_e8) ||
             (*(uint *)(*(long *)(this_00 + 0x18) + 0x134) - local_e8 < 200)) {
            lVar19 = *(long *)(this + 0x18);
            *(undefined1 *)(*(long *)(this + 0x10) + 0x103) = 0;
            *(undefined1 *)(lVar19 + 0x103) = 0;
          }
          else {
            pcVar12 = (char *)CStringManager::GetString(0x65d);
            sVar13 = _strlen(pcVar12);
            if (0x7ffffffffffffff6 < sVar13) {
                    /* WARNING: Subroutine does not return */
              FUN_100009bf0();
            }
            if (sVar13 < 0x17) {
              local_2d8 = CONCAT17((char)sVar13,(undefined7)local_2d8);
              pppppppuVar14 = &local_2e8;
            }
            else {
              uVar2 = (sVar13 & 0x7ffffffffffffff8) + 8;
              uVar4 = 0x19;
              if (uVar2 != 0x18) {
                uVar4 = uVar2;
              }
              pppppppuVar14 = operator_new(uVar4);
              local_2d8 = uVar4 | 0x8000000000000000;
              local_2e8 = pppppppuVar14;
              sStack_2e0 = sVar13;
            }
            _memmove(pppppppuVar14,pcVar12,sVar13);
            *(undefined1 *)((long)pppppppuVar14 + sVar13) = 0;
            pppppppuVar14 = local_2e8;
            if (-1 < (long)local_2d8) {
              pppppppuVar14 = &local_2e8;
            }
            BaseMenu::SetSWFText
                      ((BaseMenu *)(*(long *)puVar7 + 8),*(undefined8 *)(this + 0x10),pppppppuVar14,
                       ram0x000100fe5e40,0,0);
            lVar19 = *(long *)(this + 0x18);
            *(undefined1 *)(*(long *)(this + 0x10) + 0x103) = 1;
            *(undefined1 *)(lVar19 + 0x103) = 1;
            if ((long)local_2d8 < 0) {
              operator_delete(local_2e8);
            }
          }
        }
        if (local_a0 != (void *)0x0) {
          local_98 = local_a0;
          operator_delete(local_a0);
        }
        if (local_a1 < '\0') {
          operator_delete(local_b8);
        }
        if (local_c9 < '\0') {
          operator_delete(local_e0);
        }
        if (local_109 < '\0') {
          operator_delete(local_120);
        }
        if (local_131 < '\0') {
          operator_delete(local_148);
        }
      }
    }
  }
  return;
}
