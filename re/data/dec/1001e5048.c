// ==== _getItemNum @ 1001e5048 ====

/* BusinessSkillData::_getItemNum(unsigned int) */

int __thiscall BusinessSkillData::_getItemNum(BusinessSkillData *this,uint param_1)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  ulong uVar4;
  uint uVar5;
  long lVar6;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar3 = *(long *)(lVar3 + 0x8900);
  if ((lVar3 == 0) || (uVar4 = (ulong)*(uint *)(lVar3 + 0xef8), *(uint *)(lVar3 + 0xef8) == 0)) {
    iVar2 = 0;
  }
  else {
    iVar2 = 0;
    uVar5 = 0x15;
    do {
      if (((uVar5 < 0x1d1) && (lVar6 = *(long *)(lVar3 + 0x70 + (ulong)uVar5 * 8), lVar6 != 0)) &&
         (*(uint *)(lVar6 + 0x24) == param_1)) {
        uVar1 = *(uint *)(*(long *)(lVar6 + 0x18) + 0xc);
        if (uVar1 < 2) {
          uVar1 = 1;
        }
        iVar2 = uVar1 + iVar2;
      }
      uVar5 = uVar5 + 1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  return iVar2;
}
