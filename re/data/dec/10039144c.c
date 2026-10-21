// ==== GetDunInfoGivenSpecMap @ 10039144c ====

/* CRandDungeon::GetDunInfoGivenSpecMap(DungeonSpecificMap, tag_DungeonInfo&) */

undefined8 __thiscall
CRandDungeon::GetDunInfoGivenSpecMap(CRandDungeon *this,uint param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  
  *param_3 = 0xffffffffffffffff;
  param_3[3] = 0;
  param_3[1] = 0;
  *(undefined8 *)((long)param_3 + 0xd) = 0;
  if ((-1 < (int)param_2) &&
     ((int)param_2 < (int)((ulong)(*(long *)(this + 0x78) - *(long *)(this + 0x70)) >> 5))) {
    puVar1 = (undefined8 *)(*(long *)(this + 0x70) + (ulong)param_2 * 0x20);
    uVar2 = *(undefined4 *)(puVar1 + 2);
    uVar4 = puVar1[1];
    uVar3 = *puVar1;
    *(undefined1 *)((long)param_3 + 0x14) = *(undefined1 *)((long)puVar1 + 0x14);
    uVar5 = puVar1[3];
    param_3[1] = uVar4;
    *param_3 = uVar3;
    *(undefined4 *)(param_3 + 2) = uVar2;
    param_3[3] = uVar5;
    return 1;
  }
  return 0;
}
