// ==== RideDownMount @ 100151c20 ====

/* Unit::RideDownMount(bool) */

void Unit::RideDownMount(bool param_1)

{
  ulong uVar1;
  Model *this;
  undefined8 *puVar2;
  StateManager *pSVar3;
  undefined8 uVar4;
  undefined8 local_30;
  float local_28;
  
  uVar1 = (ulong)param_1;
  this = *(Model **)(uVar1 + 0x80);
  if (this != (Model *)0x0) {
    if (*(char *)(uVar1 + 0x94) == '\x01') {
      puVar2 = (undefined8 *)Model::GetScale(this);
      local_28 = *(float *)(uVar1 + 0x90);
      local_30 = CONCAT44((float)((ulong)*puVar2 >> 0x20) * local_28,(float)*puVar2 * local_28);
      local_28 = *(float *)(puVar2 + 1) * local_28;
      Model::SetScale(*(Model **)(uVar1 + 0x80),(vector3d *)&local_30);
      this = *(Model **)(uVar1 + 0x80);
      if (this == (Model *)0x0) goto LAB_100151c8c;
    }
    this[8] = (Model)0x0;
  }
LAB_100151c8c:
  LocatableObject::RideDownMount(param_1);
  pSVar3 = *(StateManager **)(uVar1 + 0x498);
  if (*(char *)(uVar1 + 0x20e) == '\x01') {
    StateManager::SetState(pSVar3,8,0);
    *(undefined1 *)(uVar1 + 0x20e) = 0;
  }
  else {
    uVar4 = StateManager::GetState(pSVar3,1);
    StateManager::SetState(pSVar3,uVar4,0);
  }
  return;
}
