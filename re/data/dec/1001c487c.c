// ==== GetCategoryByItem @ 1001c487c ====

/* AUCTION::CAuctionCategory::GetCategoryByItem(Item&, unsigned int&, unsigned int&) */

void __thiscall
AUCTION::CAuctionCategory::GetCategoryByItem
          (CAuctionCategory *this,Item *param_1,uint *param_2,uint *param_3)

{
  bool bVar1;
  long lVar2;
  ulong uVar3;
  code *pcVar4;
  CAuctionCategory *pCVar5;
  undefined8 local_58;
  undefined4 local_50;
  undefined8 local_4c;
  
  *param_2 = 0;
  *param_3 = 0;
  lVar2 = Item::GetProto(param_1);
  if (lVar2 != 0) {
    *param_2 = 0;
    *param_3 = 0;
    local_4c = 0;
    local_58 = *(undefined8 *)(lVar2 + 4);
    local_50 = *(undefined4 *)(lVar2 + 0x2c);
    pCVar5 = this + 8;
    lVar2 = 0xb;
    do {
      pcVar4 = *(code **)(pCVar5 + -8);
      if ((*(ulong *)pCVar5 & 1) != 0) {
        pcVar4 = *(code **)(*(long *)(this + ((long)*(ulong *)pCVar5 >> 1)) +
                           ((ulong)pcVar4 & 0xffffffff));
      }
      uVar3 = (*pcVar4)(this + ((long)*(ulong *)pCVar5 >> 1),&local_58);
      if ((uVar3 & 1) != 0) break;
      pCVar5 = pCVar5 + 0x10;
      bVar1 = lVar2 != 0;
      lVar2 = lVar2 + -1;
    } while (bVar1);
    *param_2 = (uint)local_4c;
    *param_3 = local_4c._4_4_;
  }
  return;
}
