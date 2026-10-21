// ==== Init @ 100253534 ====

/* DlgLogin::Init() */

void __thiscall DlgLogin::Init(DlgLogin *this)

{
  DlgLogin *pDVar1;
  BaseMenu *pBVar2;
  undefined *puVar3;
  long lVar4;
  undefined8 uVar5;
  undefined *puVar6;
  character *pcVar7;
  long lVar8;
  undefined **ppuVar9;
  ButtonUnitEX aBStack_78 [48];
  undefined2 local_48 [12];
  
  puVar3 = PTR_s_instance_100f7db80;
  lVar8 = *(long *)PTR_s_instance_100f7db80;
  lVar4 = 0;
  if (lVar8 != 0) {
    lVar4 = lVar8 + 8;
  }
  *(long *)(this + 0x60) = lVar4;
  *(uint *)(this + 300) = *(uint *)(this + 300) | 0x400;
  lVar4 = RenderFX::Find(*(RenderFX **)(lVar8 + 0x28),"LGM.dlgInformation");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgHelp");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgAbout");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgLanguage");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgServerList");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgOption");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgLanguage_no_kr");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.dlgLanguage_kr");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel");
  *(long *)(this + 600) = lVar4;
  if (lVar4 != 0) {
    *(byte *)(lVar4 + 0x103) = _g_beforeLogin & _g_bCheckedVersion;
  }
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.btnMoreGame");
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  *(undefined8 *)(this + 8) = *(undefined8 *)(this + 600);
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.btnAbout");
  *(undefined8 *)(this + 0x338) = uVar5;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.textGLLoginHint");
  *(undefined8 *)(this + 0x460) = uVar5;
  lVar4 = FUN_100253d38("LGM.login_panel.inputAccount");
  if ((((((lVar4 == 0) && (lVar4 = FUN_100253d38("LGM.login_panel.inputUser"), lVar4 == 0)) &&
        (lVar4 = FUN_100253d38("LGM.login_panel.inputUsername"), lVar4 == 0)) &&
       (((lVar4 = FUN_100253d38("LGM.login_panel.btnAccount.inputAccount"), lVar4 == 0 &&
         (lVar4 = FUN_100253d38("LGM.login_panel.btnAccount.textAccount"), lVar4 == 0)) &&
        ((lVar4 = FUN_100253d38("LGM.login_panel.btnAccount.txtAccount"), lVar4 == 0 &&
         ((lVar4 = FUN_100253d38("LGM.login_panel.bkgAccount"), lVar4 == 0 &&
          (lVar4 = FUN_100253d38("LGM.login_panel.btnAccount"), lVar4 == 0)))))))) &&
      (lVar4 = FUN_100253d38("inputAccount"), lVar4 == 0)) &&
     ((((lVar4 = FUN_100253d38("inputUser"), lVar4 == 0 &&
        (lVar4 = FUN_100253d38("inputUsername"), lVar4 == 0)) &&
       (lVar4 = FUN_100253d38("btnAccount.inputAccount"), lVar4 == 0)) &&
      (((lVar4 = FUN_100253d38("btnAccount.textAccount"), lVar4 == 0 &&
        (lVar4 = FUN_100253d38("btnAccount.txtAccount"), lVar4 == 0)) &&
       (lVar4 = FUN_100253d38("bkgAccount"), lVar4 == 0)))))) {
    lVar8 = FUN_100253d38("btnAccount");
    lVar4 = 0;
    if (lVar8 != 0) {
      lVar4 = lVar8;
    }
  }
  *(long *)(this + 0x318) = lVar4;
  lVar4 = FUN_100253d38("LGM.login_panel.inputPassword");
  if (((((lVar4 == 0) && (lVar4 = FUN_100253d38("LGM.login_panel.inputPassWord"), lVar4 == 0)) &&
       ((lVar4 = FUN_100253d38("LGM.login_panel.btnPassword.inputPassword"), lVar4 == 0 &&
        (((((lVar4 = FUN_100253d38("LGM.login_panel.btnPassword.textPassword"), lVar4 == 0 &&
            (lVar4 = FUN_100253d38("LGM.login_panel.btnPassword.textPassWord"), lVar4 == 0)) &&
           (lVar4 = FUN_100253d38("LGM.login_panel.btnPassword.txtPassword"), lVar4 == 0)) &&
          ((lVar4 = FUN_100253d38("LGM.login_panel.btnPassword.txtPassWord"), lVar4 == 0 &&
           (lVar4 = FUN_100253d38("LGM.login_panel.bkgPassword"), lVar4 == 0)))) &&
         (lVar4 = FUN_100253d38("LGM.login_panel.btnPassword"), lVar4 == 0)))))) &&
      ((lVar4 = FUN_100253d38("inputPassword"), lVar4 == 0 &&
       (lVar4 = FUN_100253d38("inputPassWord"), lVar4 == 0)))) &&
     ((lVar4 = FUN_100253d38("btnPassword.inputPassword"), lVar4 == 0 &&
      ((((lVar4 = FUN_100253d38("btnPassword.textPassword"), lVar4 == 0 &&
         (lVar4 = FUN_100253d38("btnPassword.textPassWord"), lVar4 == 0)) &&
        (lVar4 = FUN_100253d38("btnPassword.txtPassword"), lVar4 == 0)) &&
       ((lVar4 = FUN_100253d38("btnPassword.txtPassWord"), lVar4 == 0 &&
        (lVar4 = FUN_100253d38("bkgPassword"), lVar4 == 0)))))))) {
    lVar8 = FUN_100253d38("btnPassword");
    lVar4 = 0;
    if (lVar8 != 0) {
      lVar4 = lVar8;
    }
  }
  *(long *)(this + 800) = lVar4;
  lVar4 = FUN_100253d38("LGM.login_panel.btnRemember");
  *(long *)(this + 0x350) = lVar4;
  if (lVar4 == 0) {
    uVar5 = FUN_100253d38("btnRemember");
    *(undefined8 *)(this + 0x350) = uVar5;
  }
  lVar4 = FUN_100253d38("LGM.login_panel.radioRemember");
  if (((lVar4 == 0) && (lVar4 = FUN_100253d38("LGM.login_panel.selectedRemember"), lVar4 == 0)) &&
     ((lVar4 = FUN_100253d38("LGM.login_panel.checkRemember"), lVar4 == 0 &&
      ((lVar4 = FUN_100253d38("radioRemember"), lVar4 == 0 &&
       (lVar4 = FUN_100253d38("selectedRemember"), lVar4 == 0)))))) {
    lVar8 = FUN_100253d38("checkRemember");
    lVar4 = 0;
    if (lVar8 != 0) {
      lVar4 = lVar8;
    }
  }
  *(long *)(this + 0x348) = lVar4;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnExit",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x438) = uVar5;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.textgameExit");
  *(undefined8 *)(this + 0x440) = uVar5;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnselectserver",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x378) = uVar5;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnserverannounce",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x448) = uVar5;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"textserverannounce",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x450) = uVar5;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnnewsbg",
                         *(character **)(this + 8));
  *(long *)(this + 0x498) = lVar4;
  if ((*(int *)(*(long *)PTR_s_instance_100f7da58 + 8) == 3) && (lVar4 != 0)) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  *(undefined1 *)(lVar4 + 0x103) = 0;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnnewsbg.btnnews",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x4a0) = uVar5;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnOption",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x458) = uVar5;
  local_48[0] = 0;
  if (_g_bIsCNBuild == '\x01') {
    lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.bkgRemember");
    if (lVar4 != 0) {
      *(undefined1 *)(lVar4 + 0x103) = 0;
    }
    lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.bkgAccount");
    if (lVar4 != 0) {
      *(undefined1 *)(lVar4 + 0x103) = 0;
    }
    lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.bkgPassword");
    if (lVar4 != 0) {
      *(undefined1 *)(lVar4 + 0x103) = 0;
    }
    lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"LGM.login_panel.bkgPanel");
    if (lVar4 != 0) {
      *(undefined1 *)(lVar4 + 0x103) = 0;
    }
  }
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"textOption",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x488) = uVar5;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"textVersion",
                         *(character **)(this + 8));
  *(long *)(this + 0x480) = lVar4;
  *(undefined1 *)(lVar4 + 0x103) = 0;
  uVar5 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"textGameName",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x490) = uVar5;
  (**(code **)(*(long *)this + 0xd0))(this);
  if (*(long *)(this + 0x348) != 0) {
    *(undefined1 *)(*(long *)(this + 0x348) + 0x103) = 0;
  }
  this[0x5e8] = (DlgLogin)0x0;
  LoadLocalConfig();
  EnsureLocalLoginEditBoxes(this);
  if (*(long *)(this + 0x348) != 0) {
    *(DlgLogin *)(*(long *)(this + 0x348) + 0x103) = this[0x5e8];
  }
  pDVar1 = *(DlgLogin **)(this + 0x4e8);
  if (-1 < (char)this[0x4ff]) {
    pDVar1 = this + 0x4e8;
  }
  if (((pDVar1 != (DlgLogin *)0x0) && (*(long *)puVar3 != 0)) &&
     (PTR_s_LGM_login_panel_inputAccount_100f84420 != (undefined *)0x0)) {
    ppuVar9 = &PTR_s_LGM_login_panel_inputUser_100f84428;
    do {
      lVar4 = FUN_100253d38();
      if (lVar4 != 0) {
        BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),lVar4,pDVar1,0,0,0);
        break;
      }
      puVar6 = *ppuVar9;
      ppuVar9 = ppuVar9 + 1;
    } while (puVar6 != (undefined *)0x0);
  }
  FUN_100255460(this + 0x500);
  pBVar2 = (BaseMenu *)0x0;
  if (*(long *)puVar3 != 0) {
    pBVar2 = (BaseMenu *)(*(long *)puVar3 + 8);
  }
  ButtonUnitGroupEX::Init((ButtonUnitGroupEX *)(this + 0xe8),pBVar2);
  ButtonUnitEX::ButtonUnitEX(aBStack_78);
  pBVar2 = (BaseMenu *)0x0;
  if (*(long *)puVar3 != 0) {
    pBVar2 = (BaseMenu *)(*(long *)puVar3 + 8);
  }
  ButtonUnitEX::Init(aBStack_78,pBVar2,*(character **)(this + 0x458),(character *)0x0,
                     (CallbackFuncBase *)0x0);
  ButtonUnitGroupEX::AddBtn((ButtonUnitGroupEX *)(this + 0xe8),aBStack_78);
  pBVar2 = (BaseMenu *)0x0;
  if (*(long *)puVar3 != 0) {
    pBVar2 = (BaseMenu *)(*(long *)puVar3 + 8);
  }
  ButtonUnitEX::Init(aBStack_78,pBVar2,*(character **)(this + 0x448),(character *)0x0,
                     (CallbackFuncBase *)0x0);
  ButtonUnitGroupEX::AddBtn((ButtonUnitGroupEX *)(this + 0xe8),aBStack_78);
  lVar4 = *(long *)puVar3;
  pcVar7 = (character *)RenderFX::Find(*(RenderFX **)(lVar4 + 0x28),"LGM.login_panel.btnLogin");
  ButtonUnitEX::Init(aBStack_78,(BaseMenu *)(lVar4 + 8),pcVar7,(character *)0x0,
                     (CallbackFuncBase *)0x0);
  ButtonUnitGroupEX::AddBtn((ButtonUnitGroupEX *)(this + 0xe8),aBStack_78);
  ButtonUnitEX::~ButtonUnitEX(aBStack_78);
  gameswf::as_value::drop_refs((as_value *)local_48);
  return;
}
