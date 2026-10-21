// ==== SetPresetPage @ 1002fb05c ====

/* DlgTalent::SetPresetPage(bool) */

void __thiscall DlgTalent::SetPresetPage(DlgTalent *this,bool param_1)

{
  undefined *puVar1;
  bool bVar2;
  int iVar3;
  long lVar4;
  CGameSession *this_00;
  uint uVar5;
  DlgTalent DVar6;
  long lVar7;
  undefined8 uVar8;
  void *local_48;
  undefined8 uStack_40;
  long local_38;
  
  SetPresetButtonFrame(this,*(character **)(this + 0x260),false);
  *(undefined8 *)(this + 0x260) = 0;
  *(undefined4 *)(this + 0x268) = 0xffffffff;
  if (((!param_1) || (iVar3 = RefreshPresetText(this), iVar3 != 0)) &&
     (this[0x3d8] != (DlgTalent)param_1)) {
    EndPresetInput(this);
    *(int *)(this + 0x2e8) = *(int *)(this + 0x2e8) + 1;
    if (*(long **)(this + 0x18) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x18) + 0xa8))();
    }
    puVar1 = PTR_s_instance_100f7db78;
    if (param_1) {
      DlgTalentDesc::_Close(*(DlgTalentDesc **)(*(long *)PTR_s_instance_100f7db78 + 0x3f8),false);
      if (*(long *)(this + 0x400) != 0) {
        *(undefined1 *)(*(long *)(this + 0x400) + 0x103) = 0;
      }
      *(undefined8 *)(this + 0x400) = 0;
      *(undefined8 *)(this + 0x3e0) = *(undefined8 *)(this + 0x18);
      *(undefined8 *)(this + 0x18) = 0;
      this[0x3d8] = (DlgTalent)param_1;
      uVar5 = *(uint *)(this + 300) & 0xfffffffb;
    }
    else {
      *(undefined8 *)(this + 0x18) = *(undefined8 *)(this + 0x3e0);
      *(undefined8 *)(this + 0x3e0) = 0;
      *(undefined8 *)(this + 0x3d0) = 0xffffffffffffffff;
      this[0x3d8] = (DlgTalent)param_1;
      uVar5 = *(uint *)(this + 300) | 4;
    }
    *(uint *)(this + 300) = uVar5;
    bVar2 = !param_1;
    if (*(long *)(this + 0x2f8) != 0) {
      *(bool *)(*(long *)(this + 0x2f8) + 0x103) = param_1;
    }
    lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"group",*(character **)(this + 8))
    ;
    *(bool *)(lVar4 + 0x103) = bVar2;
    if (*(character **)(this + 8) != (character *)0x0) {
      lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btnScroll",
                             *(character **)(this + 8));
      if (lVar4 != 0) {
        *(bool *)(lVar4 + 0x103) = bVar2;
      }
      if (*(character **)(this + 8) != (character *)0x0) {
        lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"lineLeft",
                               *(character **)(this + 8));
        if (lVar4 != 0) {
          *(bool *)(lVar4 + 0x103) = bVar2;
        }
        if (*(character **)(this + 8) != (character *)0x0) {
          lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"lineRight",
                                 *(character **)(this + 8));
          if (lVar4 != 0) {
            *(bool *)(lVar4 + 0x103) = bVar2;
          }
          if (*(character **)(this + 8) != (character *)0x0) {
            lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"scrollH",
                                   *(character **)(this + 8));
            if (lVar4 != 0) {
              *(bool *)(lVar4 + 0x103) = bVar2;
            }
            if ((*(character **)(this + 8) != (character *)0x0) &&
               (lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"scrollBarH",
                                       *(character **)(this + 8)), lVar4 != 0)) {
              *(bool *)(lVar4 + 0x103) = bVar2;
            }
          }
        }
      }
    }
    if (*(long *)(this + 1000) != 0) {
      *(bool *)(*(long *)(this + 1000) + 0x103) = bVar2;
    }
    lVar4 = *(long *)(this + 0x300);
    if (lVar4 != 0) {
      if (param_1) {
        DVar6 = (DlgTalent)0x0;
        this[0x308] = *(DlgTalent *)(lVar4 + 0x103);
      }
      else {
        DVar6 = this[0x308];
      }
      *(byte *)(lVar4 + 0x103) = (byte)DVar6 & 1;
    }
    if (*(long *)(this + 0x3f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x3f0) + 0x103) = 0;
    }
    lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"hot",
                           *(character **)(this + 0x2f0));
    *(bool *)(lVar4 + 0x103) = param_1;
    lVar4 = *(long *)(this + 0x410);
    lVar7 = *(long *)(lVar4 + 0x18);
    if (param_1) {
      bVar2 = false;
      *(undefined1 *)(lVar7 + 0x103) = 0;
      uVar8 = 2;
    }
    else {
      iVar3 = *(int *)(this + 0x5d8);
      *(bool *)(lVar7 + 0x103) = iVar3 == 0;
      bVar2 = iVar3 == 1;
      uVar8 = 3;
    }
    *(bool *)(*(long *)(lVar4 + 0x38) + 0x103) = bVar2;
    DlgBase::ClearControllerItems((DlgBase *)this);
    *(undefined4 *)(this + 0x120) = 0;
    (**(code **)(*(long *)this + 0x130))(this,uVar8);
    if (param_1) {
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x310),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x330),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x318),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x338),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 800),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x340),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x328),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x348),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2a0),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2a8),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x280),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x288),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x290),false,1);
      DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x298),false,1);
    }
    else {
      lVar4 = 0x38;
      do {
        DlgBase::PushControllerItem
                  ((DlgBase *)this,*(character **)(*(long *)(this + 0x428) + lVar4),false,1);
        lVar4 = lVar4 + 0x50;
      } while (lVar4 != 0x7b8);
    }
    (**(code **)(*(long *)this + 0x138))(this);
    RefreshPresetSelection(this);
    if (param_1) {
      this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
      this[0x2ed] = (DlgTalent)0x1;
      if ((((byte)this_00[0x428] & 1) == 0) && (((byte)this_00[0x42b] & 1) == 0)) {
        local_48 = (void *)0x0;
        uStack_40 = 0;
        local_38 = 0;
        CGameSession::RequestTalentPreset(this_00,0,0,(string *)&local_48);
        if (local_38 < 0) {
          operator_delete(local_48);
        }
      }
      UpdatePresetPage(this);
    }
    else {
      lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if (lVar4 != 0) {
        (**(code **)(*(long *)this + 0x90))(this);
      }
      if (*(long **)(this + 0x18) != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001002fb4dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(**(long **)(this + 0x18) + 0xa8))();
        return;
      }
    }
  }
  return;
}
