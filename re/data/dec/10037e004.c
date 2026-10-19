// ==== ItemClickedCallback @ 10037e004 ====

/* CPageBid::ItemClickedCallback(void*) */

void __thiscall CPageBid::ItemClickedCallback(CPageBid *this,void *param_1)

{
  DlgGoodsDesc *pDVar1;
  CPageBid *pCVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined *puVar7;
  long lVar8;
  long lVar9;
  DlgGoodsDesc *pDVar10;
  long *plVar11;
  character *pcVar12;
  DlgGoodsDesc *pDVar13;
  DlgGoodsDesc *pDVar14;
  character *this_00;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  
  puVar7 = PTR_s_instance_100f7dbe0;
  if (param_1 != (void *)0x0) {
    lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar3 = *(uint *)((long)param_1 + 8);
    if ((uVar3 < 0x19) && ((int)uVar3 < *(int *)(lVar8 + 0x7eb4))) {
      this_00 = *(character **)((long)param_1 + 0x50);
      pDVar14 = *(DlgGoodsDesc **)(*(long *)PTR_s_instance_100f7db78 + 0x398);
      pcVar12 = *(character **)(this + 0x358);
      if (pcVar12 == this_00) {
        pcVar12[0x103] = (character)0x0;
        *(undefined8 *)(this + 0x358) = 0;
        DlgGoodsDesc::_Close(SUB81(pDVar14,0));
        return;
      }
      if (pcVar12 != (character *)0x0) {
        pcVar12[0x103] = (character)0x0;
        *(undefined8 *)(this + 0x358) = 0;
        DlgGoodsDesc::_Close(SUB81(pDVar14,0));
      }
      *(character **)(this + 0x358) = this_00;
      this_00[0x103] = (character)0x1;
      lVar9 = gameswf::character::get_world_matrix(this_00);
      fVar16 = *(float *)(lVar9 + 8);
      lVar9 = gameswf::character::get_world_matrix(this_00);
      fVar15 = *(float *)(lVar9 + 0x14);
      fVar17 = *(float *)(this + 0x7b4);
      fVar18 = *(float *)(this + 0x7b0);
      fVar19 = *(float *)(this + 0x7bc);
      fVar20 = *(float *)(this + 0x7b8);
      lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar7);
      uVar4 = *(uint *)((long)param_1 + 8);
      if ((uVar4 < 0x19) && ((int)uVar4 < *(int *)(lVar9 + 0x7eb4))) {
        lVar9 = lVar9 + (ulong)uVar4 * 0x70;
        uVar5 = *(undefined4 *)(lVar9 + 0x764);
        uVar6 = *(undefined4 *)(lVar9 + 0x750);
        pDVar1 = pDVar14 + 600;
        pCVar2 = this + 600;
        pDVar10 = pDVar1;
        do {
          pDVar10 = *(DlgGoodsDesc **)(pDVar10 + 8);
          pDVar13 = pDVar1;
          if (pDVar10 == pDVar1) goto LAB_10037e184;
        } while (*(CPageBid **)(pDVar10 + 0x10) != pCVar2);
        lVar9 = *(long *)pDVar10;
        plVar11 = *(long **)(pDVar10 + 8);
        *(long **)(lVar9 + 8) = plVar11;
        *plVar11 = lVar9;
        *(long *)(pDVar14 + 0x268) = *(long *)(pDVar14 + 0x268) + -1;
        operator_delete(pDVar10);
LAB_10037e184:
        do {
          pDVar13 = *(DlgGoodsDesc **)(pDVar13 + 8);
          if (pDVar13 == pDVar1) {
            plVar11 = operator_new(0x18);
            plVar11[2] = (long)pCVar2;
            lVar9 = *(long *)(pDVar14 + 600);
            *plVar11 = lVar9;
            plVar11[1] = (long)pDVar1;
            *(long **)(lVar9 + 8) = plVar11;
            *(long **)(pDVar14 + 600) = plVar11;
            *(long *)(pDVar14 + 0x268) = *(long *)(pDVar14 + 0x268) + 1;
            break;
          }
        } while (*(CPageBid **)(pDVar13 + 0x10) != pCVar2);
        DlgGoodsDesc::SetItem
                  (pDVar14,lVar8 + (ulong)uVar3 * 0x100 + 0x1240,
                   (int)(fVar16 / 20.0 + ((fVar17 - fVar18) / 20.0) * 0.5),
                   (int)(fVar15 / 20.0 + ((fVar19 - fVar20) / 20.0) * 0.5),8,CONCAT44(uVar5,uVar6));
        return;
      }
    }
  }
  return;
}
