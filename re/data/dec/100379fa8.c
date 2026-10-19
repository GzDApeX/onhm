// ==== ItemClickedCallback @ 100379fa8 ====

/* CPageAuctionList::ItemClickedCallback(void*) */

void __thiscall CPageAuctionList::ItemClickedCallback(CPageAuctionList *this,void *param_1)

{
  DlgGoodsDesc *pDVar1;
  CPageAuctionList *pCVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined *puVar6;
  long lVar7;
  long lVar8;
  DlgGoodsDesc *pDVar9;
  long *plVar10;
  undefined8 uVar11;
  character *pcVar12;
  DlgGoodsDesc *pDVar13;
  DlgGoodsDesc *pDVar14;
  undefined4 *puVar15;
  character *this_00;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  
  puVar6 = PTR_s_instance_100f7dbe0;
  if (param_1 != (void *)0x0) {
    lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar3 = *(uint *)((long)param_1 + 8);
    if ((uVar3 < 0x19) && ((int)uVar3 < *(int *)(lVar7 + 0x7eb4))) {
      this_00 = *(character **)((long)param_1 + 0x50);
      pDVar14 = *(DlgGoodsDesc **)(*(long *)PTR_s_instance_100f7db78 + 0x398);
      pcVar12 = *(character **)(this + 0x2c0);
      if (pcVar12 == this_00) {
        pcVar12[0x103] = (character)0x0;
        *(undefined8 *)(this + 0x2c0) = 0;
        DlgGoodsDesc::_Close(SUB81(pDVar14,0));
        return;
      }
      if (pcVar12 != (character *)0x0) {
        pcVar12[0x103] = (character)0x0;
        *(undefined8 *)(this + 0x2c0) = 0;
        DlgGoodsDesc::_Close(SUB81(pDVar14,0));
      }
      *(character **)(this + 0x2c0) = this_00;
      this_00[0x103] = (character)0x1;
      lVar8 = gameswf::character::get_world_matrix(this_00);
      fVar16 = *(float *)(lVar8 + 8);
      lVar8 = gameswf::character::get_world_matrix(this_00);
      fVar17 = *(float *)(lVar8 + 0x14);
      fVar18 = *(float *)(this + 0x64c);
      fVar20 = *(float *)(this + 0x648);
      fVar19 = *(float *)(this + 0x654);
      fVar21 = *(float *)(this + 0x650);
      lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)puVar6);
      uVar4 = *(uint *)((long)param_1 + 8);
      if ((uVar4 < 0x19) && ((int)uVar4 < *(int *)(lVar8 + 0x7eb4))) {
        puVar15 = (undefined4 *)(lVar8 + (ulong)uVar4 * 0x70 + 0x750);
      }
      else {
        puVar15 = (undefined4 *)0x0;
      }
      pDVar1 = pDVar14 + 600;
      pCVar2 = this + 600;
      pDVar9 = pDVar1;
      if (*(int *)(this + 0x664) == 0) {
        do {
          pDVar9 = *(DlgGoodsDesc **)(pDVar9 + 8);
          pDVar13 = pDVar1;
          if (pDVar9 == pDVar1) goto LAB_10037a218;
        } while (*(CPageAuctionList **)(pDVar9 + 0x10) != pCVar2);
        lVar8 = *(long *)pDVar9;
        plVar10 = *(long **)(pDVar9 + 8);
        *(long **)(lVar8 + 8) = plVar10;
        *plVar10 = lVar8;
        *(long *)(pDVar14 + 0x268) = *(long *)(pDVar14 + 0x268) + -1;
        operator_delete(pDVar9);
LAB_10037a218:
        do {
          pDVar13 = *(DlgGoodsDesc **)(pDVar13 + 8);
          if (pDVar13 == pDVar1) {
            plVar10 = operator_new(0x18);
            plVar10[2] = (long)pCVar2;
            lVar8 = *(long *)(pDVar14 + 600);
            *plVar10 = lVar8;
            plVar10[1] = (long)pDVar1;
            *(long **)(lVar8 + 8) = plVar10;
            *(long **)(pDVar14 + 600) = plVar10;
            *(long *)(pDVar14 + 0x268) = *(long *)(pDVar14 + 0x268) + 1;
            break;
          }
        } while (*(CPageAuctionList **)(pDVar13 + 0x10) != pCVar2);
        uVar5 = *puVar15;
        uVar11 = 6;
      }
      else {
        do {
          pDVar9 = *(DlgGoodsDesc **)(pDVar9 + 8);
          pDVar13 = pDVar1;
          if (pDVar9 == pDVar1) goto LAB_10037a14c;
        } while (*(CPageAuctionList **)(pDVar9 + 0x10) != pCVar2);
        lVar8 = *(long *)pDVar9;
        plVar10 = *(long **)(pDVar9 + 8);
        *(long **)(lVar8 + 8) = plVar10;
        *plVar10 = lVar8;
        *(long *)(pDVar14 + 0x268) = *(long *)(pDVar14 + 0x268) + -1;
        operator_delete(pDVar9);
LAB_10037a14c:
        do {
          pDVar13 = *(DlgGoodsDesc **)(pDVar13 + 8);
          if (pDVar13 == pDVar1) {
            plVar10 = operator_new(0x18);
            plVar10[2] = (long)pCVar2;
            lVar8 = *(long *)(pDVar14 + 600);
            *plVar10 = lVar8;
            plVar10[1] = (long)pDVar1;
            *(long **)(lVar8 + 8) = plVar10;
            *(long **)(pDVar14 + 600) = plVar10;
            *(long *)(pDVar14 + 0x268) = *(long *)(pDVar14 + 0x268) + 1;
            break;
          }
        } while (*(CPageAuctionList **)(pDVar13 + 0x10) != pCVar2);
        uVar5 = *puVar15;
        uVar11 = 9;
      }
      DlgGoodsDesc::SetItem
                (pDVar14,lVar7 + (ulong)uVar3 * 0x100 + 0x1240,
                 (int)(fVar16 / 20.0 + ((fVar18 - fVar20) / 20.0) * 0.5),
                 (int)(fVar17 / 20.0 + ((fVar19 - fVar21) / 20.0) * 0.5),uVar11,uVar5);
      return;
    }
  }
  return;
}
