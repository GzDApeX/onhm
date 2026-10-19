// ==== _InitData @ 1003575ec ====

/* WARNING: Removing unreachable block (ram,0x00010035767c) */
/* MenuUI::CAuctionTimeData::_InitData() */

void __thiscall MenuUI::CAuctionTimeData::_InitData(CAuctionTimeData *this)

{
  undefined8 *puVar1;
  CAuctionTimeData *pCVar2;
  long lVar3;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  
  pCVar2 = this + 8;
  for (lVar3 = *(long *)(this + 0x10); *(long *)pCVar2 != lVar3; lVar3 = lVar3 + -0x28) {
  }
  *(long *)(this + 0x10) = *(long *)pCVar2;
  local_58 = (void *)0x0;
  uStack_50 = 0;
  local_48 = 0;
  uStack_3c = CONCAT31(uStack_3c._1_3_,1);
  CStringManager::GetString(0x376);
  std::string::assign((char *)&local_58);
  local_38 = 0;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x375);
  std::string::assign((char *)&local_58);
  local_38 = 1;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x374);
  std::string::assign((char *)&local_58);
  local_38 = 2;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  if (local_48 < 0) {
    operator_delete(local_58);
  }
  return;
}
