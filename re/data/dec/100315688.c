// ==== onClicked @ 100315688 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgTrade::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgTrade::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  char *pcVar1;
  long *plVar2;
  uint uVar3;
  bool bVar4;
  float fVar5;
  float fVar6;
  undefined *puVar7;
  undefined *puVar8;
  int iVar9;
  long lVar10;
  long *plVar11;
  DlgGoodsDesc *pDVar12;
  character *pcVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  long lVar16;
  long lVar17;
  DlgMsgInput *pDVar18;
  
  puVar8 = PTR_s_instance_100f7dbe0;
  pcVar13 = (character *)(ulong)(uint)param_3;
  lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (pcVar13 == *(character **)(param_1 + 0x298)) {
    CGameSession::SendPlayerTradeCancel
              (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar10 + 0x8920));
    lVar16 = ObjectMgr::GetHero(*(ObjectMgr **)puVar8);
    *(undefined8 *)(lVar10 + 0x8920) = 0;
    *(undefined4 *)(lVar10 + 0x8928) = 0;
    *(undefined1 *)(lVar10 + 0x8990) = 0;
    *(undefined8 *)(lVar10 + 0x892c) = 0xffffffffffffffff;
    *(undefined8 *)(lVar10 + 0x8934) = 0xffffffffffffffff;
    *(undefined8 *)(lVar10 + 0x893c) = 0xffffffffffffffff;
    *(undefined8 *)(lVar10 + 0x8950) = 0;
    *(undefined8 *)(lVar10 + 0x8948) = 0;
    *(undefined8 *)(lVar10 + 0x8960) = 0;
    *(undefined8 *)(lVar10 + 0x8958) = 0;
    *(undefined8 *)(lVar10 + 0x8970) = 0;
    *(undefined8 *)(lVar10 + 0x8968) = 0;
    *(undefined8 *)(lVar10 + 0x8980) = 0;
    *(undefined8 *)(lVar10 + 0x8978) = 0;
    *(undefined8 *)(lVar10 + 0x8988) = 0;
    PlayerTradeTargetData::Reset((PlayerTradeTargetData *)(lVar16 + 0x8998));
                    /* WARNING: Could not recover jumptable at 0x0001003157e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    return;
  }
  if (pcVar13 == *(character **)(param_1 + 0x2a0)) {
    pDVar18 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
    if (pDVar18 != (DlgMsgInput *)0x0) {
      param_1[0x3b8] = '\x01';
      param_1[0x3b9] = '\0';
      param_1[0x3ba] = '\0';
      param_1[0x3bb] = '\0';
      puVar15 = operator_new(0x20);
      *puVar15 = &PTR_FUN_100e8da30;
      puVar15[1] = MessageInputCallback;
      puVar15[2] = 0;
      puVar15[3] = param_1;
      iVar9 = 0x2ff;
      goto LAB_10031593c;
    }
  }
  else {
    if (pcVar13 == *(character **)(param_1 + 0x2a8)) {
      pDVar18 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
      if (pDVar18 == (DlgMsgInput *)0x0) {
        return;
      }
      param_1[0x3b8] = '\x02';
      param_1[0x3b9] = '\0';
      param_1[0x3ba] = '\0';
      param_1[0x3bb] = '\0';
      puVar15 = operator_new(0x20);
      *puVar15 = &PTR_FUN_100e8da30;
      puVar15[1] = MessageInputCallback;
      puVar15[2] = 0;
      puVar15[3] = param_1;
      iVar9 = 0x300;
LAB_10031593c:
      uVar14 = CStringManager::GetString(iVar9);
      DlgMsgInput::StartInput(pDVar18,uVar14,ram0x000100fee338,puVar15,100,1);
      return;
    }
    if ((*(character **)(param_1 + 0x2f0) != (character *)0x0) &&
       (iVar9 = IsCharacterOrDescendant(pcVar13,*(character **)(param_1 + 0x2f0)), iVar9 != 0)) {
      bVar4 = (bool)((*(byte *)(lVar10 + 0x8990) ^ 0xff) & 1);
      *(bool *)(lVar10 + 0x8990) = bVar4;
      *(undefined1 *)(*(long *)(param_1 + 0x2f0) + 0x103) = 0;
      *(undefined1 *)(*(long *)(param_1 + 0x2f8) + 0x103) = 0;
      *(undefined1 *)(*(long *)(param_1 + 0x300) + 0x103) = 1;
      *(undefined1 *)(*(long *)(param_1 + 0x308) + 0x103) = 1;
      param_1[0x330] = '\0';
      CGameSession::SendPlayerTradeConfirm
                (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar10 + 0x8920),bVar4);
      UpdateItem((DlgTrade *)param_1);
      return;
    }
    puVar15 = *(undefined8 **)(param_1 + 0x348);
    if (((character *)*puVar15 == pcVar13) && (*(long *)(*(long *)(param_1 + 0x360) + 8) != 0)) {
      lVar10 = 0;
    }
    else if (((character *)puVar15[0xb] == pcVar13) &&
            (*(long *)(*(long *)(param_1 + 0x360) + 0x18) != 0)) {
      lVar10 = 1;
      puVar15 = puVar15 + 0xb;
    }
    else if (((character *)puVar15[0x16] == pcVar13) &&
            (*(long *)(*(long *)(param_1 + 0x360) + 0x28) != 0)) {
      lVar10 = 2;
      puVar15 = puVar15 + 0x16;
    }
    else if (((character *)puVar15[0x21] == pcVar13) &&
            (*(long *)(*(long *)(param_1 + 0x360) + 0x38) != 0)) {
      lVar10 = 3;
      puVar15 = puVar15 + 0x21;
    }
    else if (((character *)puVar15[0x2c] == pcVar13) &&
            (*(long *)(*(long *)(param_1 + 0x360) + 0x48) != 0)) {
      lVar10 = 4;
      puVar15 = puVar15 + 0x2c;
    }
    else {
      if (((character *)puVar15[0x37] != pcVar13) ||
         (*(long *)(*(long *)(param_1 + 0x360) + 0x58) == 0)) {
        puVar15 = *(undefined8 **)(param_1 + 0x378);
        if (((character *)*puVar15 == pcVar13) && (*(long *)(*(long *)(param_1 + 0x390) + 8) != 0))
        {
          lVar10 = 0;
        }
        else if (((character *)puVar15[0xb] == pcVar13) &&
                (*(long *)(*(long *)(param_1 + 0x390) + 0x18) != 0)) {
          lVar10 = 1;
          puVar15 = puVar15 + 0xb;
        }
        else if (((character *)puVar15[0x16] == pcVar13) &&
                (*(long *)(*(long *)(param_1 + 0x390) + 0x28) != 0)) {
          lVar10 = 2;
          puVar15 = puVar15 + 0x16;
        }
        else if (((character *)puVar15[0x21] == pcVar13) &&
                (*(long *)(*(long *)(param_1 + 0x390) + 0x38) != 0)) {
          lVar10 = 3;
          puVar15 = puVar15 + 0x21;
        }
        else if (((character *)puVar15[0x2c] == pcVar13) &&
                (*(long *)(*(long *)(param_1 + 0x390) + 0x48) != 0)) {
          lVar10 = 4;
          puVar15 = puVar15 + 0x2c;
        }
        else {
          if ((character *)puVar15[0x37] != pcVar13) {
            return;
          }
          if (*(long *)(*(long *)(param_1 + 0x390) + 0x58) == 0) {
            return;
          }
          lVar10 = 5;
          puVar15 = puVar15 + 0x37;
        }
        lVar16 = puVar15[1];
        lVar17 = *(long *)(param_1 + 0x2d8);
        if (lVar16 == lVar17) {
          *(undefined1 *)(lVar17 + 0x103) = 0;
          param_1[0x2d8] = '\0';
          param_1[0x2d9] = '\0';
          param_1[0x2da] = '\0';
          param_1[0x2db] = '\0';
          param_1[0x2dc] = '\0';
          param_1[0x2dd] = '\0';
          param_1[0x2de] = '\0';
          param_1[0x2df] = '\0';
          goto LAB_100315b60;
        }
        if (*(long *)(param_1 + 0x2d0) != 0) {
          *(undefined1 *)(*(long *)(param_1 + 0x2d0) + 0x103) = 0;
          param_1[0x2d0] = '\0';
          param_1[0x2d1] = '\0';
          param_1[0x2d2] = '\0';
          param_1[0x2d3] = '\0';
          param_1[0x2d4] = '\0';
          param_1[0x2d5] = '\0';
          param_1[0x2d6] = '\0';
          param_1[0x2d7] = '\0';
        }
        if (lVar17 != 0) {
          *(undefined1 *)(lVar17 + 0x103) = 0;
        }
        *(undefined1 *)(lVar16 + 0x103) = 1;
        *(long *)(param_1 + 0x2d8) = lVar16;
        puVar7 = PTR_s_instance_100f7db78;
        iVar9 = FUN_1001eb960(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398) + 600,
                              param_1 + 600);
        if (iVar9 != 0) {
          DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)puVar7 + 0x398),0));
        }
        lVar16 = ObjectMgr::GetHero(*(ObjectMgr **)puVar8);
        lVar16 = *(long *)(lVar16 + lVar10 * 8 + 0x89a8);
        if (lVar16 == 0) {
          return;
        }
        lVar17 = gameswf::character::get_world_matrix
                           (*(character **)(*(long *)(param_1 + 0x378) + lVar10 * 0x58));
        fVar5 = *(float *)(lVar17 + 8);
        lVar10 = gameswf::character::get_world_matrix
                           (*(character **)(*(long *)(param_1 + 0x378) + lVar10 * 0x58));
        fVar6 = *(float *)(lVar10 + 0x14);
        FUN_1001eb960(*(long *)(*(long *)puVar7 + 0x398) + 600,param_1 + 600);
        FUN_1001eb9c0(*(long *)(*(long *)puVar7 + 0x398) + 600,param_1 + 600);
        pDVar12 = *(DlgGoodsDesc **)(*(long *)puVar7 + 0x398);
        uVar14 = 5;
        goto LAB_100315d00;
      }
      lVar10 = 5;
      puVar15 = puVar15 + 0x37;
    }
    lVar16 = puVar15[1];
    lVar17 = *(long *)(param_1 + 0x2d0);
    if (lVar16 == lVar17) {
      *(undefined1 *)(lVar17 + 0x103) = 0;
      param_1[0x2d0] = '\0';
      param_1[0x2d1] = '\0';
      param_1[0x2d2] = '\0';
      param_1[0x2d3] = '\0';
      param_1[0x2d4] = '\0';
      param_1[0x2d5] = '\0';
      param_1[0x2d6] = '\0';
      param_1[0x2d7] = '\0';
LAB_100315b60:
      DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x398),0));
      return;
    }
    if (*(long *)(param_1 + 0x2d8) != 0) {
      *(undefined1 *)(*(long *)(param_1 + 0x2d8) + 0x103) = 0;
      param_1[0x2d8] = '\0';
      param_1[0x2d9] = '\0';
      param_1[0x2da] = '\0';
      param_1[0x2db] = '\0';
      param_1[0x2dc] = '\0';
      param_1[0x2dd] = '\0';
      param_1[0x2de] = '\0';
      param_1[0x2df] = '\0';
    }
    if (lVar17 != 0) {
      *(undefined1 *)(lVar17 + 0x103) = 0;
    }
    *(undefined1 *)(lVar16 + 0x103) = 1;
    puVar7 = PTR_s_instance_100f7db78;
    *(long *)(param_1 + 0x2d0) = lVar16;
    lVar16 = *(long *)(*(long *)puVar7 + 0x398);
    pcVar1 = param_1 + 600;
    plVar11 = (long *)(lVar16 + 600);
    do {
      plVar11 = (long *)plVar11[1];
      if (plVar11 == (long *)(lVar16 + 600)) goto LAB_100315a90;
    } while ((char *)plVar11[2] != pcVar1);
    lVar17 = *plVar11;
    plVar2 = (long *)plVar11[1];
    *(long **)(lVar17 + 8) = plVar2;
    *plVar2 = lVar17;
    *(long *)(lVar16 + 0x268) = *(long *)(lVar16 + 0x268) + -1;
    operator_delete(plVar11);
    DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)puVar7 + 0x398),0));
LAB_100315a90:
    lVar16 = ObjectMgr::GetHero(*(ObjectMgr **)puVar8);
    lVar17 = ObjectMgr::GetHero(*(ObjectMgr **)puVar8);
    uVar3 = *(uint *)(lVar16 + lVar10 * 4 + 0x892c);
    if ((uVar3 < 0x1d1) &&
       (lVar16 = *(long *)(*(long *)(lVar17 + 0x8900) + (ulong)uVar3 * 8 + 0x70), lVar16 != 0)) {
      lVar17 = gameswf::character::get_world_matrix
                         (*(character **)(*(long *)(param_1 + 0x348) + lVar10 * 0x58));
      fVar5 = *(float *)(lVar17 + 8);
      lVar10 = gameswf::character::get_world_matrix
                         (*(character **)(*(long *)(param_1 + 0x348) + lVar10 * 0x58));
      fVar6 = *(float *)(lVar10 + 0x14);
      FUN_1001eb960(*(long *)(*(long *)puVar7 + 0x398) + 600,pcVar1);
      FUN_1001eb9c0(*(long *)(*(long *)puVar7 + 0x398) + 600,pcVar1);
      pDVar12 = *(DlgGoodsDesc **)(*(long *)puVar7 + 0x398);
      uVar14 = 0;
LAB_100315d00:
      DlgGoodsDesc::SetItem
                (pDVar12,lVar16,(int)(fVar5 / 20.0 + 25.0),(int)(fVar6 / 20.0 + 25.0),uVar14,0);
      return;
    }
  }
  return;
}
