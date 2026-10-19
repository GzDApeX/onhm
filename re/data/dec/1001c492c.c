// ==== GetCategoryByItemProto @ 1001c492c ====

/* AUCTION::CAuctionCategory::GetCategoryByItemProto(ItemPrototype const&, unsigned int&, unsigned
   int&) */

void __thiscall
AUCTION::CAuctionCategory::GetCategoryByItemProto
          (CAuctionCategory *this,ItemPrototype *param_1,uint *param_2,uint *param_3)

{
  bool bVar1;
  ulong uVar2;
  long lVar3;
  code *pcVar4;
  CAuctionCategory *pCVar5;
  undefined8 local_58;
  undefined4 local_50;
  undefined8 local_4c;
  
  *param_2 = 0;
  *param_3 = 0;
  local_4c = 0;
  local_58 = *(undefined8 *)(param_1 + 4);
  local_50 = *(undefined4 *)(param_1 + 0x2c);
  pCVar5 = this + 8;
  lVar3 = 0xb;
  do {
    pcVar4 = *(code **)(pCVar5 + -8);
    if ((*(ulong *)pCVar5 & 1) != 0) {
      pcVar4 = *(code **)(*(long *)(this + ((long)*(ulong *)pCVar5 >> 1)) +
                         ((ulong)pcVar4 & 0xffffffff));
    }
    uVar2 = (*pcVar4)(this + ((long)*(ulong *)pCVar5 >> 1),&local_58);
    if ((uVar2 & 1) != 0) break;
    pCVar5 = pCVar5 + 0x10;
    bVar1 = lVar3 != 0;
    lVar3 = lVar3 + -1;
  } while (bVar1);
  *param_2 = (uint)local_4c;
  *param_3 = local_4c._4_4_;
  return;
}
