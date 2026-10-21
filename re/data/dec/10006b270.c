// ==== FUN_10006b270 @ 10006b270 ====

void FUN_10006b270(undefined8 *param_1,uint param_2,ulong param_3,long param_4,int param_5,
                  undefined8 *param_6)

{
  ulong uVar1;
  undefined8 *puVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char local_61;
  char **local_60;
  char *pcStack_58;
  undefined8 *local_50;
  char *local_48;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (4 < param_2) {
    return;
  }
  if ((int)param_3 == 0) {
    return;
  }
  if (param_2 == 0) {
    if (param_4 != 0) {
      return;
    }
LAB_10006b2f0:
    if (param_5 != 0) {
      return;
    }
  }
  else {
    if (param_4 == 0) {
      return;
    }
    if (param_2 == 1) goto LAB_10006b2f0;
    if (param_5 - 9U < 0xfffffff8) {
      return;
    }
    if (param_2 == 2) {
      iVar3 = FUN_10006dbe0(param_6);
      if (iVar3 == 0) {
        return;
      }
      pcVar4 = (char *)param_1[1];
      pcVar5 = (char *)param_1[2];
      goto LAB_10006b314;
    }
  }
  uVar1 = param_6[1];
  if (-1 < (char)*(byte *)((long)param_6 + 0x17)) {
    uVar1 = (ulong)*(byte *)((long)param_6 + 0x17);
  }
  if (uVar1 != 0) {
    return;
  }
  pcVar4 = (char *)0x0;
  pcVar5 = (char *)0x0;
LAB_10006b314:
  local_61 = '\x01';
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < pcVar5) {
    local_48 = pcVar4 + 1;
    *pcVar4 = '\x01';
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = (char)param_2;
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)param_3;
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_3 = param_3 & 0xffffffff;
  param_1[1] = local_48;
  local_61 = (char)(param_3 >> 8);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)(param_3 >> 0x10);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = (char)(param_3 >> 0x18);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)param_4;
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = (char)((ulong)param_4 >> 8);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)((ulong)param_4 >> 0x10);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = (char)((ulong)param_4 >> 0x18);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)((ulong)param_4 >> 0x20);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = (char)((ulong)param_4 >> 0x28);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)((ulong)param_4 >> 0x30);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = (char)((ulong)param_4 >> 0x38);
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  local_61 = (char)param_5;
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (pcVar4 < (char *)param_1[2]) {
    local_48 = pcVar4 + 1;
    *pcVar4 = local_61;
  }
  else {
    local_50 = param_1;
    local_48 = pcVar4;
    FUN_10006ddc4(&local_60);
  }
  param_1[1] = local_48;
  local_61 = *(char *)(param_6 + 1);
  if (-1 < *(char *)((long)param_6 + 0x17)) {
    local_61 = *(char *)((long)param_6 + 0x17);
  }
  local_60 = &local_48;
  pcStack_58 = &local_61;
  if (local_48 < (char *)param_1[2]) {
    *local_48 = local_61;
    pcVar4 = local_48 + 1;
    local_50 = param_1;
  }
  else {
    local_50 = param_1;
    FUN_10006ddc4(&local_60);
    pcVar4 = local_48;
  }
  param_1[1] = pcVar4;
  uVar1 = param_6[1];
  puVar2 = (undefined8 *)*param_6;
  if (-1 < (char)*(byte *)((long)param_6 + 0x17)) {
    uVar1 = (ulong)*(byte *)((long)param_6 + 0x17);
    puVar2 = param_6;
  }
  FUN_10006de8c(param_1,pcVar4,puVar2,(long)puVar2 + uVar1);
  return;
}
