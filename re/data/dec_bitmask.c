// ==== Init @ 1003d5ae8 ====

/* CBitMask::Init(INetPacket&) */

void __thiscall CBitMask::Init(CBitMask *this,INetPacket *param_1)

{
  uint uVar1;
  size_t sVar2;
  ulong uVar3;
  uint in_w10;
  ulong uVar4;
  ulong uVar5;
  undefined4 local_48;
  undefined4 local_44;
  
  uVar4 = *(long *)(param_1 + 0x18) + 4;
  if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
    in_w10 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar4;
    if (in_w10 == 0) {
      return;
    }
  }
  uVar5 = (ulong)in_w10;
  uVar4 = uVar5 + 0x1f >> 5;
  local_48 = 0;
  if (uVar4 != *(long *)(this + 8) - *(long *)this >> 2) {
    FUN_1003d5f40(this,uVar4,&local_48);
  }
  *(ulong *)(this + 0x18) = uVar5;
  uVar1 = in_w10 & 0x1f;
  if ((in_w10 & 0x1f) != 0) {
    *(uint *)(*(long *)(this + 8) + -4) =
         *(uint *)(*(long *)(this + 8) + -4) & (-1 << (ulong)uVar1 ^ 0xffffffffU);
  }
  uVar3 = (ulong)(in_w10 + 0x1f >> 5);
  FUN_1000bcab0(this + 0x20,uVar3);
  sVar2 = uVar3 * 4;
  if (*(long *)(param_1 + 0x18) + sVar2 <= *(ulong *)(param_1 + 0x28)) {
    _memcpy(*(void **)(this + 0x20),(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
            sVar2);
    *(size_t *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + sVar2;
  }
  _memmove(*(void **)this,*(void **)(this + 0x20),
           *(long *)(this + 0x28) - (long)*(void **)(this + 0x20));
  local_44 = 0;
  if (uVar4 != *(long *)(this + 8) - *(long *)this >> 2) {
    FUN_1003d5f40(this,uVar4,&local_44);
  }
  *(ulong *)(this + 0x18) = uVar5;
  if (uVar1 != 0) {
    *(uint *)(*(long *)(this + 8) + -4) =
         *(uint *)(*(long *)(this + 8) + -4) & (-1 << (ulong)uVar1 ^ 0xffffffffU);
  }
  return;
}



// ==== FindFirst @ 1003d5d8c ====

/* CBitMask::FindFirst() */

long __thiscall CBitMask::FindFirst(CBitMask *this)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  uint uVar4;
  uint *puVar5;
  int iVar6;
  long lVar7;
  uint uVar8;
  
  lVar7 = *(long *)(this + 8) - (long)*(uint **)this;
  if (lVar7 != 0) {
    lVar3 = 0;
    lVar7 = lVar7 >> 2;
    puVar5 = *(uint **)this;
    do {
      uVar4 = *puVar5;
      if (uVar4 != 0) {
        uVar4 = uVar4 & -uVar4;
        if (uVar4 == 1) {
          return -lVar3;
        }
        iVar6 = 0;
        uVar8 = 0x10;
        do {
          uVar2 = uVar4 >> uVar8;
          uVar1 = 0;
          if (uVar2 != 0) {
            uVar1 = uVar8;
          }
          uVar8 = uVar8 / 2;
          iVar6 = uVar1 + iVar6;
          if (uVar2 != 0) {
            uVar4 = uVar2;
          }
        } while (uVar4 != 1);
        return iVar6 - lVar3;
      }
      lVar3 = lVar3 + -0x20;
      lVar7 = lVar7 + -1;
      puVar5 = puVar5 + 1;
    } while (lVar7 != 0);
  }
  return -1;
}



