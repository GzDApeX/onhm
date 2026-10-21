// ==== FUN_100032acc @ 100032acc ====

bool FUN_100032acc(undefined8 *param_1,undefined8 *param_2)

{
  size_t sVar1;
  size_t sVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  
  bVar5 = *(byte *)((long)param_1 + 0x17);
  sVar1 = param_1[1];
  if (-1 < (char)bVar5) {
    sVar1 = (ulong)bVar5;
  }
  bVar6 = *(byte *)((long)param_2 + 0x17);
  sVar2 = param_2[1];
  if (-1 < (char)bVar6) {
    sVar2 = (ulong)bVar6;
  }
  if (sVar1 == sVar2) {
    puVar3 = (void *)*param_1;
    if (-1 < (char)bVar5) {
      puVar3 = param_1;
    }
    puVar4 = (void *)*param_2;
    if (-1 < (char)bVar6) {
      puVar4 = param_2;
    }
    iVar7 = _memcmp(puVar3,puVar4,sVar1);
    return iVar7 != 0;
  }
  return true;
}
