// ==== onClicked @ 100266b34 ====

/* DlgLootDice::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgLootDice::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  char *pcVar1;
  undefined *puVar2;
  character *this;
  CGameSession *this_00;
  DlgGoodsDesc *pDVar3;
  ulonglong uVar4;
  int iVar5;
  character *pcVar6;
  bool bVar7;
  long lVar8;
  long *plVar9;
  DlgGoodsDesc *pDVar10;
  long lVar11;
  long *plVar12;
  DlgGoodsDesc *pDVar13;
  long lVar14;
  float fVar15;
  float fVar16;
  
  pcVar6 = (character *)(ulong)(uint)param_3;
  if (*(long *)(param_1 + 0x2e8) == 0) {
    return;
  }
  lVar14 = *(long *)(param_1 + 0x2d8);
  if (pcVar6 == *(character **)(param_1 + 0x260)) {
    this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
    uVar4 = *(ulonglong *)(lVar14 + 0x118);
    iVar5 = *(int *)(lVar14 + 0x30);
    bVar7 = true;
  }
  else {
    if (pcVar6 != *(character **)(param_1 + 0x268)) {
      this = *(character **)(param_1 + 0x280);
      if ((int)*(long *)(param_1 + 0x2e8) < 1 || pcVar6 != this) {
        return;
      }
      lVar8 = *(long *)(param_1 + 0x288);
      lVar11 = *(long *)(param_1 + 0x278);
      if (lVar8 == lVar11) {
        *(undefined1 *)(lVar11 + 0x103) = 0;
        param_1[0x278] = '\0';
        param_1[0x279] = '\0';
        param_1[0x27a] = '\0';
        param_1[0x27b] = '\0';
        param_1[0x27c] = '\0';
        param_1[0x27d] = '\0';
        param_1[0x27e] = '\0';
        param_1[0x27f] = '\0';
        DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x398),0));
        return;
      }
      if (lVar11 != 0) {
        *(undefined1 *)(lVar11 + 0x103) = 0;
      }
      *(undefined1 *)(lVar8 + 0x103) = 1;
      puVar2 = PTR_s_instance_100f7db78;
      *(long *)(param_1 + 0x278) = lVar8;
      lVar8 = *(long *)(*(long *)puVar2 + 0x398);
      pcVar1 = param_1 + 600;
      plVar9 = (long *)(lVar8 + 600);
      do {
        plVar9 = (long *)plVar9[1];
        if (plVar9 == (long *)(lVar8 + 600)) goto LAB_100266cac;
      } while ((char *)plVar9[2] != pcVar1);
      lVar11 = *plVar9;
      plVar12 = (long *)plVar9[1];
      *(long **)(lVar11 + 8) = plVar12;
      *plVar12 = lVar11;
      *(long *)(lVar8 + 0x268) = *(long *)(lVar8 + 0x268) + -1;
      operator_delete(plVar9);
      DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)puVar2 + 0x398),0));
      this = *(character **)(param_1 + 0x280);
LAB_100266cac:
      lVar8 = gameswf::character::get_world_matrix(this);
      fVar15 = *(float *)(lVar8 + 8);
      lVar8 = gameswf::character::get_world_matrix(*(character **)(param_1 + 0x280));
      fVar16 = *(float *)(lVar8 + 0x14);
      lVar8 = *(long *)puVar2;
      pDVar13 = *(DlgGoodsDesc **)(lVar8 + 0x398);
      pDVar3 = pDVar13 + 600;
      do {
        pDVar3 = *(DlgGoodsDesc **)(pDVar3 + 8);
        if (pDVar3 == pDVar13 + 600) goto LAB_100266d2c;
      } while (*(char **)(pDVar3 + 0x10) != pcVar1);
      lVar8 = *(long *)pDVar3;
      plVar9 = *(long **)(pDVar3 + 8);
      *(long **)(lVar8 + 8) = plVar9;
      *plVar9 = lVar8;
      *(long *)(pDVar13 + 0x268) = *(long *)(pDVar13 + 0x268) + -1;
      operator_delete(pDVar3);
      lVar8 = *(long *)puVar2;
      pDVar13 = *(DlgGoodsDesc **)(lVar8 + 0x398);
LAB_100266d2c:
      pDVar3 = pDVar13 + 600;
      pDVar10 = pDVar3;
      do {
        pDVar10 = *(DlgGoodsDesc **)(pDVar10 + 8);
        if (pDVar10 == pDVar3) {
          plVar9 = operator_new(0x18);
          plVar9[2] = (long)pcVar1;
          lVar11 = *(long *)(pDVar13 + 600);
          *plVar9 = lVar11;
          plVar9[1] = (long)pDVar3;
          *(long **)(lVar11 + 8) = plVar9;
          *(long **)(pDVar13 + 600) = plVar9;
          *(long *)(pDVar13 + 0x268) = *(long *)(pDVar13 + 0x268) + 1;
          pDVar13 = *(DlgGoodsDesc **)(lVar8 + 0x398);
          break;
        }
      } while (*(char **)(pDVar10 + 0x10) != pcVar1);
      DlgGoodsDesc::SetItem
                (pDVar13,lVar14 + 0x10,(int)(fVar15 / 20.0 + 25.0),(int)(fVar16 / 20.0 + 25.0),5,0);
      return;
    }
    this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
    uVar4 = *(ulonglong *)(lVar14 + 0x118);
    iVar5 = *(int *)(lVar14 + 0x30);
    bVar7 = false;
  }
  CGameSession::SendRollRequest(this_00,uVar4,iVar5,bVar7);
  plVar12 = *(long **)(param_1 + 0x2d8);
  lVar14 = *plVar12;
  plVar9 = (long *)plVar12[1];
  *(long **)(lVar14 + 8) = plVar9;
  *plVar9 = lVar14;
  *(long *)(param_1 + 0x2e8) = *(long *)(param_1 + 0x2e8) + -1;
  Item::~Item((Item *)(plVar12 + 2));
  operator_delete(plVar12);
  return;
}
