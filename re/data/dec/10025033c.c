// ==== onClicked @ 10025033c ====

/* DlgLeaderBoard::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgLeaderBoard::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  character *pcVar9;
  long lVar10;
  int *piVar11;
  matrix *this;
  Item *pIVar12;
  long lVar13;
  CGameSession *pCVar14;
  character *pcVar15;
  long lVar16;
  DlgItemInfo *this_00;
  float fVar17;
  float fVar18;
  void *local_d0;
  undefined8 uStack_c8;
  long local_c0;
  float local_b0;
  float fStack_ac;
  float local_a8;
  float fStack_a4;
  
  puVar3 = PTR_s_instance_100f7db78;
  puVar2 = PTR_s_instance_100f7da78;
  pcVar15 = (character *)(ulong)(uint)param_3;
  if (pcVar15 != *(character **)(param_1 + 0x2f0)) {
    lVar16 = 0;
    do {
      if (pcVar15 == *(character **)(param_1 + lVar16 * 8 + 0x360)) {
        pcVar9 = (character *)
                 RenderFX::Find(*(RenderFX **)(*(long *)(param_1 + 0x60) + 0x20),"itemIcon1",
                                *(character **)(param_1 + lVar16 * 8 + 0x360));
        if (pcVar9 == (character *)0x0) {
          pcVar9 = *(character **)(param_1 + lVar16 * 8 + 0x360);
        }
        lVar10 = gameswf::character::get_world_matrix(pcVar9);
        fVar17 = *(float *)(lVar10 + 8);
        lVar10 = gameswf::character::get_world_matrix(pcVar9);
        fVar18 = *(float *)(lVar10 + 0x14);
        (**(code **)(*(long *)pcVar9 + 0x260))(pcVar9,&local_b0);
        lVar10 = *(long *)(param_1 + lVar16 * 8 + 0x360);
        if (*(character **)(lVar10 + 0x78) != (character *)0x0) {
          piVar11 = *(int **)(lVar10 + 0x70);
          if ((*(byte *)(piVar11 + 1) & 1) == 0) {
            iVar8 = *piVar11;
            *piVar11 = iVar8 + -1;
            if (iVar8 + -1 == 0) {
              gameswf::free_internal(piVar11,0);
            }
            *(undefined8 *)(lVar10 + 0x70) = 0;
            *(undefined8 *)(lVar10 + 0x78) = 0;
          }
          else {
            this = (matrix *)gameswf::character::get_world_matrix(*(character **)(lVar10 + 0x78));
            gameswf::matrix::transform(this,(rect *)&local_b0);
          }
        }
        fVar7 = fStack_a4;
        fVar6 = local_a8;
        fVar5 = fStack_ac;
        fVar4 = local_b0;
        this_00 = *(DlgItemInfo **)(*(long *)puVar3 + 800);
        pIVar12 = (Item *)CLeaderBoard::GetShowItem
                                    (*(CLeaderBoard **)puVar2,(int)lVar16,*(ushort *)(param_1 + 600)
                                    );
        if (pIVar12 != (Item *)0x0) {
          DlgItemInfo::SetItemInfoAndShow
                    (this_00,pIVar12,(int)(fVar17 / 20.0 + ((fVar5 - fVar4) / 20.0) * 0.5),
                     (int)(fVar18 / 20.0 + ((fVar7 - fVar6) / 20.0) * 0.5),false,ShowItemHot,
                     *(void **)(param_1 + lVar16 * 8 + 0x360),HideItemHot,
                     *(void **)(param_1 + lVar16 * 8 + 0x360));
        }
      }
      puVar1 = PTR_s_instance_100f7da70;
      lVar16 = lVar16 + 1;
    } while (lVar16 != 3);
    lVar10 = 0;
    lVar16 = 0;
    do {
      pcVar9 = *(character **)(*(long *)(param_1 + 0x260) + lVar10 + 0x50);
      if (pcVar15 == *(character **)(*(long *)(param_1 + 0x260) + lVar10 + 0x48)) {
        if (pcVar9 != (character *)0x0) {
          pcVar9[0x103] = (character)0x1;
        }
      }
      else if (((pcVar15 == pcVar9 && pcVar9 != (character *)0x0) &&
               (iVar8 = ScrollCycle::GetElementItemData
                                  (*(ScrollCycle **)(param_1 + 0x228),(int)lVar16), -1 < iVar8)) &&
              (lVar13 = CLeaderBoard::GetDataByIndex
                                  (*(CLeaderBoard **)puVar2,*(ushort *)(param_1 + 600),iVar8),
              lVar13 != 0)) {
        pCVar14 = *(CGameSession **)puVar1;
        if (*(char *)(lVar13 + 0x27) < '\0') {
          FUN_10000f614(&local_d0,*(undefined8 *)(lVar13 + 0x10),*(undefined8 *)(lVar13 + 0x18));
        }
        else {
          uStack_c8 = *(undefined8 *)(lVar13 + 0x18);
          local_d0 = *(void **)(lVar13 + 0x10);
          local_c0 = *(long *)(lVar13 + 0x20);
        }
        CGameSession::SendSocialAddByName(pCVar14,&local_d0,1);
        if (local_c0 < 0) {
          operator_delete(local_d0);
        }
      }
      lVar16 = lVar16 + 1;
      lVar10 = lVar10 + 0x70;
    } while (lVar16 != 10);
    return;
  }
  DlgItemInfo::HideInfo(SUB81(*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 800),0),true);
  DlgBase::Show((DlgBase *)param_1,false,true);
  Reset((DlgLeaderBoard *)param_1);
  return;
}
