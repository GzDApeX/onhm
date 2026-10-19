// ==== InitFocusedItems @ 1001c2dc0 ====

/* DlgAuction::InitFocusedItems() */

void __thiscall DlgAuction::InitFocusedItems(DlgAuction *this)

{
  DlgAuction *pDVar1;
  int iVar2;
  undefined8 *puVar3;
  long lVar4;
  undefined8 **local_40;
  DlgAuction *pDStack_38;
  DlgAuction *local_30;
  undefined8 *local_28;
  
  DlgBase::ClearControllerItems((DlgBase *)this);
  pDVar1 = this + 0x208;
  puVar3 = *(undefined8 **)(this + 0x208);
  *(undefined8 **)(this + 0x210) = puVar3;
  pDStack_38 = this + 0x290;
  local_40 = &local_28;
  if (puVar3 < *(undefined8 **)(this + 0x218)) {
    local_28 = puVar3 + 1;
    *puVar3 = *(undefined8 *)pDStack_38;
  }
  else {
    local_30 = pDVar1;
    local_28 = puVar3;
    FUN_100015a00(&local_40);
  }
  *(undefined8 **)(this + 0x210) = local_28;
  pDStack_38 = this + 0x298;
  local_40 = &local_28;
  if (local_28 < *(undefined8 **)(this + 0x218)) {
    *local_28 = *(undefined8 *)pDStack_38;
    puVar3 = local_28 + 1;
  }
  else {
    local_30 = pDVar1;
    FUN_100015a00(&local_40);
    puVar3 = local_28;
  }
  *(undefined8 **)(this + 0x210) = puVar3;
  pDStack_38 = this + 0x2a0;
  local_40 = &local_28;
  if (puVar3 < *(undefined8 **)(this + 0x218)) {
    local_28 = puVar3 + 1;
    *puVar3 = *(undefined8 *)pDStack_38;
  }
  else {
    local_30 = pDVar1;
    local_28 = puVar3;
    FUN_100015a00(&local_40);
  }
  *(undefined8 **)(this + 0x210) = local_28;
  pDStack_38 = this + 0x2a8;
  local_40 = &local_28;
  if (local_28 < *(undefined8 **)(this + 0x218)) {
    *local_28 = *(undefined8 *)pDStack_38;
    puVar3 = local_28 + 1;
    local_30 = pDVar1;
  }
  else {
    local_30 = pDVar1;
    FUN_100015a00(&local_40);
    puVar3 = local_28;
  }
  *(undefined8 **)(this + 0x210) = puVar3;
  *(undefined8 *)(this + 0x150) = 0;
  *(undefined8 *)(this + 0x140) = 0;
  *(undefined8 *)(this + 0x110) = 0;
  iVar2 = *(int *)(this + 0x2d0);
  if (iVar2 - 2U < 2) {
    DlgBase::PushControllerItemFromChild((DlgBase *)this,*(DlgBase **)(this + 0x268),1);
    lVar4 = *(long *)(*(long *)(this + 0x268) + 0x360);
  }
  else {
    if (iVar2 == 1) {
      *(uint *)(this + 0x128) = *(uint *)(this + 0x128) | 0xc0;
      *(undefined8 *)(this + 0x150) =
           **(undefined8 **)(*(long *)(*(long *)(this + 0x260) + 0x228) + 0x98);
      *(undefined8 *)(this + 0x140) = *(undefined8 *)(*(long *)(this + 0x260) + 0x3f8);
      *(undefined4 *)(this + 0x220) = 0x41a00000;
      (**(code **)(*(long *)this + 0x130))(this,6);
      DlgBase::PushControllerItemFromChild((DlgBase *)this,*(DlgBase **)(this + 0x260),1);
      (**(code **)(*(long *)this + 0x138))(this);
      *(undefined8 *)(this + 0x110) = *(undefined8 *)(*(long *)(this + 0x260) + 0x110);
      return;
    }
    if (iVar2 != 0) {
      return;
    }
    DlgBase::PushControllerItemFromChild((DlgBase *)this,*(DlgBase **)(this + 600),1);
    lVar4 = *(long *)(*(long *)(this + 600) + 0x4c8);
  }
  *(undefined8 *)(this + 0x150) = *(undefined8 *)(lVar4 + 8);
  *(undefined8 *)(this + 0x140) = *(undefined8 *)(lVar4 + 0xd8);
  return;
}
