// ==== onClicked @ 10037e768 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageBid::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageBid::onClicked(CPageBid *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  CPageBid CVar4;
  undefined4 uVar5;
  character *pcVar6;
  character *pcVar7;
  character *pcVar8;
  DlgMsgInput *pDVar9;
  long *plVar10;
  
  if ((param_2 == (character *)0x0) ||
     ((*(long **)(this + 0x20) != (long *)0x0 &&
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 == 0)))) {
    return;
  }
  FUN_1002c4cb4(this + 0x4b0,param_1,param_2,param_3,param_4);
  FUN_10037eb24(this + 0x818,param_1,param_2,param_3,param_4);
  FUN_10037eee0(this + 0xae8,param_1,param_2,param_3,param_4);
  FUN_10037f29c(this + 0xdb8,param_1,param_2,param_3,param_4);
  pcVar6 = *(character **)(this + 0x2e8);
  if (pcVar6 != param_2) {
    *(undefined1 *)(*(long *)(this + 0xa80) + 0x103) = 0;
  }
  pcVar7 = *(character **)(this + 0x2d8);
  if (pcVar7 != param_2) {
    *(undefined1 *)(*(long *)(this + 0xd50) + 0x103) = 0;
  }
  pcVar8 = *(character **)(this + 0x2e0);
  if (((pcVar8 == param_2) ||
      (*(undefined1 *)(*(long *)(this + 0x1020) + 0x103) = 0, pcVar6 == param_2)) ||
     (pcVar7 == param_2)) {
    *(undefined1 *)(*(long *)(this + 0x368) + 0x103) = 0;
  }
  if (*(character **)(this + 0x2c8) == param_2) {
    pDVar9 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
    if (pDVar9 == (DlgMsgInput *)0x0) {
      return;
    }
    puVar2 = operator_new(0x28);
    *puVar2 = &PTR_FUN_100e916b8;
    puVar2[1] = MessageInputCallback;
    puVar2[2] = 0;
    puVar2[3] = this;
    uVar5 = 1;
LAB_10037e97c:
    *(undefined4 *)(puVar2 + 4) = uVar5;
    uVar3 = CStringManager::GetString(0x36d);
    DlgMsgInput::StartInput(pDVar9,uVar3,ram0x000100ff08c8,puVar2,100,1);
    return;
  }
  if (*(character **)(this + 0x2d0) == param_2) {
    pDVar9 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
    if (pDVar9 == (DlgMsgInput *)0x0) {
      return;
    }
    puVar2 = operator_new(0x28);
    *puVar2 = &PTR_FUN_100e916b8;
    puVar2[1] = MessageInputCallback;
    puVar2[2] = 0;
    puVar2[3] = this;
    uVar5 = 2;
    goto LAB_10037e97c;
  }
  if (pcVar6 == param_2) {
    return;
  }
  if (pcVar7 == param_2) {
    return;
  }
  if (pcVar8 == param_2) {
    return;
  }
  if (*(character **)(this + 0x2f0) == param_2) {
    if (*(int *)(this + 0x7f4) == 4) goto LAB_10037ea8c;
    uVar5 = 4;
LAB_10037eaf4:
    *(undefined4 *)(this + 0x7f4) = uVar5;
    CVar4 = (CPageBid)0x1;
  }
  else {
    if (*(character **)(this + 0x2f8) == param_2) {
      if (*(int *)(this + 0x7f4) != 2) {
        uVar5 = 2;
        goto LAB_10037eaf4;
      }
    }
    else if (*(character **)(this + 0x300) == param_2) {
      if (*(int *)(this + 0x7f4) != 1) {
        CVar4 = (CPageBid)0x1;
        *(undefined4 *)(this + 0x7f4) = 1;
        goto LAB_10037eafc;
      }
    }
    else if (*(character **)(this + 0x308) == param_2) {
      if (*(int *)(this + 0x7f4) != 7) {
        uVar5 = 7;
        goto LAB_10037eaf4;
      }
    }
    else {
      if (*(character **)(this + 0x310) != param_2) {
        if ((*(character **)(this + 0x3f0) != (character *)0x0) &&
           (iVar1 = IsCharacterOrDescendant(param_2,*(character **)(this + 0x3f0)), iVar1 != 0)) {
          ResetBid(this);
          return;
        }
        if ((*(character **)(this + 0x458) != (character *)0x0) &&
           (iVar1 = IsCharacterOrDescendant(param_2,*(character **)(this + 0x458)), iVar1 != 0)) {
          plVar10 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x398);
          iVar1 = (**(code **)(*plVar10 + 0xa0))(plVar10);
          if (iVar1 != 0) {
            *(undefined1 *)(*(long *)(this + 0x358) + 0x103) = 0;
            *(undefined8 *)(this + 0x358) = 0;
            DlgGoodsDesc::_Close(SUB81(plVar10,0));
          }
          *(undefined4 *)(this + 0x3d0) = 1;
          *(undefined4 *)(this + 0x7c0) = 1;
          *(undefined4 *)(this + 0x1198) = 1;
          QueryData(this);
          *(undefined1 *)(*(long *)(this + 0x368) + 0x103) = 1;
          return;
        }
        if ((*(character **)(this + 0x370) == param_2) && (1 < *(int *)(this + 0x3d0))) {
          iVar1 = *(int *)(this + 0x3d0) + -1;
        }
        else {
          if (*(character **)(this + 0x378) != param_2) {
            return;
          }
          if (*(int *)(this + 0x3d4) <= *(int *)(this + 0x3d0)) {
            return;
          }
          iVar1 = *(int *)(this + 0x3d0) + 1;
        }
        goto LAB_10037eb04;
      }
      if (*(int *)(this + 0x7f4) != 5) {
        uVar5 = 5;
        goto LAB_10037eaf4;
      }
    }
LAB_10037ea8c:
    CVar4 = (CPageBid)((byte)this[0x7f8] ^ 1);
  }
LAB_10037eafc:
  this[0x7f8] = CVar4;
  iVar1 = 1;
LAB_10037eb04:
  *(int *)(this + 0x3d0) = iVar1;
  *(int *)(this + 0x7c0) = iVar1;
  QueryData(this);
  return;
}
