// ==== ShowTabContent @ 1002de548 ====

/* DlgStore::ShowTabContent(SCHEME_TAB) */

void __thiscall DlgStore::ShowTabContent(DlgStore *this,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  DlgStore *pDVar4;
  vector *pvVar5;
  long lVar6;
  undefined1 uVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  char acStack_b8 [128];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  pDVar4 = (DlgStore *)FUN_100079f98("public_b");
  if ((param_2 == 2) && ((int)pDVar4 != 0)) {
    if (*(long *)(this + 0x280) != 0) {
      lVar13 = *(long *)(this + 0x270);
      lVar12 = *(long *)(this + 0x278);
      lVar11 = *(long *)(this + 0x288);
      lVar10 = *(long *)(this + 0x290);
      lVar9 = *(long *)(this + 0x298);
      lVar8 = *(long *)(this + 0x2a0);
      lVar6 = *(long *)(this + 0x2a8);
      *(undefined1 *)(*(long *)(this + 0x280) + 0x103) = 1;
      if (lVar13 != 0) {
        *(undefined1 *)(lVar13 + 0x103) = 1;
      }
      if (lVar12 != 0) {
        *(undefined1 *)(lVar12 + 0x103) = 1;
      }
      if (lVar11 != 0) {
        *(undefined1 *)(lVar11 + 0x103) = 1;
      }
      if (lVar10 != 0) {
        *(undefined1 *)(lVar10 + 0x103) = 1;
      }
      if (lVar9 != 0) {
        *(undefined1 *)(lVar9 + 0x103) = 1;
      }
      if (lVar8 != 0) {
        *(undefined1 *)(lVar8 + 0x103) = 1;
      }
      if (lVar6 != 0) {
        *(undefined1 *)(lVar6 + 0x103) = 1;
      }
      lVar6 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"groupSub",
                             *(character **)(this + 8));
      if (lVar6 != 0) {
        *(undefined1 *)(lVar6 + 0x103) = 0;
      }
    }
    ButtonUnit::SetVisable((ButtonUnit *)(this + 0x9d0),false);
    if (*(long *)(this + 600) != 0) {
      *(undefined1 *)(*(long *)(this + 600) + 0x103) = 0;
    }
    if (*(long *)(this + 0x260) != 0) {
      *(undefined1 *)(*(long *)(this + 0x260) + 0x103) = 0;
    }
    if (*(long *)(this + 0x9c0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x9c0) + 0x103) = 0;
    }
    if (*(long *)(this + 0xae8) != 0) {
      *(undefined1 *)(*(long *)(this + 0xae8) + 0x103) = 0;
    }
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x998),"",DAT_100fecdb0,0,1);
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
      UpdateCdkPage(this);
      return;
    }
    goto LAB_1002de9b4;
  }
  iVar1 = 2;
  if ((param_2 == 1 & s_hideSubscriptionPage) == 0) {
    iVar1 = param_2;
  }
  if (*(long *)(this + 0x9c0) != 0) {
    *(undefined1 *)(*(long *)(this + 0x9c0) + 0x103) = 0;
  }
  if (iVar1 < 2) {
    if (iVar1 == 0) {
      ButtonUnit::SetVisable((ButtonUnit *)(this + 0x9d0),false);
      this[0xbcc] = (DlgStore)0x0;
      *(undefined1 *)(*(long *)(this + 3000) + 0x103) = 0;
      this[0xbfc] = (DlgStore)0x1;
      *(undefined1 *)(*(long *)(this + 0xbe8) + 0x103) = 1;
      uVar3 = DAT_100fecd70;
      iVar2 = s_heroStone;
      if ((DlgBase::g_arrIsDataGot & 1) == 0) {
        pDVar4 = (DlgStore *)
                 BaseMenu::SetSWFText
                           (*(BaseMenu **)(this + 0xbe0),*(undefined8 *)(this + 0xbf0),"",
                            DAT_100fecd70,0,0);
      }
      else {
        *(int *)(this + 0xbf8) = s_heroStone;
        CStringManager::FormatNumber(iVar2,acStack_b8,0x80);
        pDVar4 = (DlgStore *)
                 BaseMenu::SetSWFText
                           (*(BaseMenu **)(this + 0xbe0),*(undefined8 *)(this + 0xbf0),acStack_b8,
                            uVar3,0,0);
      }
      CStoreLotto::s_bDisable_close = 0;
      if (*(long *)(this + 0x260) != 0) {
        *(undefined1 *)(*(long *)(this + 0x260) + 0x103) = 1;
      }
      *(undefined1 *)(*(long *)(this + 600) + 0x103) = s_bHasSubscriFunc;
    }
    else if (iVar1 == 1) {
      ButtonUnit::SetVisable((ButtonUnit *)(this + 0x9d0),false);
      uVar7 = 1;
      this[0xbcc] = (DlgStore)0x1;
      *(undefined1 *)(*(long *)(this + 3000) + 0x103) = 1;
      this[0xbfc] = (DlgStore)0x0;
      *(undefined1 *)(*(long *)(this + 0xbe8) + 0x103) = 0;
      lVar6 = *(long *)(this + 0x260);
      pvVar5 = (vector *)&m_vecSubscription;
      if (lVar6 != 0) goto LAB_1002de964;
      goto LAB_1002de968;
    }
  }
  else {
    if (iVar1 == 2) {
      this[0xbcc] = (DlgStore)0x1;
      *(undefined1 *)(*(long *)(this + 3000) + 0x103) = 1;
      uVar3 = DAT_100fecd70;
      iVar2 = s_heroStone;
      if ((DlgBase::g_arrIsDataGot & 1) == 0) {
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(this + 0xbb0),*(undefined8 *)(this + 0xbc0),"",DAT_100fecd70,0,0);
      }
      else {
        *(int *)(this + 0xbc8) = s_heroStone;
        CStringManager::FormatNumber(iVar2,acStack_b8,0x80);
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(this + 0xbb0),*(undefined8 *)(this + 0xbc0),acStack_b8,uVar3,0,0);
      }
      this[0xbfc] = (DlgStore)0x0;
      *(undefined1 *)(*(long *)(this + 0xbe8) + 0x103) = 0;
      lVar6 = *(long *)(this + 0x260);
      pvVar5 = (vector *)&m_vecRuneStone;
      if (lVar6 != 0) {
        uVar7 = 0;
LAB_1002de964:
        *(undefined1 *)(lVar6 + 0x103) = uVar7;
      }
LAB_1002de968:
      lVar6 = *(long *)(this + 600);
      uVar7 = s_bHasSubscriFunc;
LAB_1002de974:
      *(undefined1 *)(lVar6 + 0x103) = uVar7;
    }
    else {
      if (iVar1 != 3) goto LAB_1002de980;
      this[0xbcc] = (DlgStore)0x1;
      *(undefined1 *)(*(long *)(this + 3000) + 0x103) = 1;
      uVar3 = DAT_100fecd70;
      iVar2 = s_heroStone;
      if ((DlgBase::g_arrIsDataGot & 1) == 0) {
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(this + 0xbb0),*(undefined8 *)(this + 0xbc0),"",DAT_100fecd70,0,0);
      }
      else {
        *(int *)(this + 0xbc8) = s_heroStone;
        CStringManager::FormatNumber(iVar2,acStack_b8,0x80);
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(this + 0xbb0),*(undefined8 *)(this + 0xbc0),acStack_b8,uVar3,0,0);
      }
      this[0xbfc] = (DlgStore)0x0;
      *(undefined1 *)(*(long *)(this + 0xbe8) + 0x103) = 0;
      if (*(long *)(this + 0x260) != 0) {
        *(undefined1 *)(*(long *)(this + 0x260) + 0x103) = 0;
      }
      *(undefined1 *)(*(long *)(this + 600) + 0x103) = s_bHasSubscriFunc;
      lVar6 = *(long *)(this + 0x9c0);
      pvVar5 = (vector *)&m_vecGolds;
      if (lVar6 != 0) {
        uVar7 = 0;
        goto LAB_1002de974;
      }
    }
    pDVar4 = (DlgStore *)InitTexture(this,pvVar5);
  }
LAB_1002de980:
  ShowPromotionMsg(pDVar4,iVar1);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
LAB_1002de9b4:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
