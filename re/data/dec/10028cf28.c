// ==== UpdateGuildInfo @ 10028cf28 ====

/* DlgPlayerLink::UpdateGuildInfo() */

void __thiscall DlgPlayerLink::UpdateGuildInfo(DlgPlayerLink *this)

{
  bool bVar1;
  long lVar2;
  byte bVar3;
  ulong uVar4;
  int *piVar5;
  
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (((lVar2 == 0) || (*(int *)(lVar2 + 0x2b40) == 0)) ||
     (uVar4 = (ulong)*(uint *)(lVar2 + 0x7eb0), (int)*(uint *)(lVar2 + 0x7eb0) < 1)) {
    bVar3 = 1;
  }
  else {
    bVar1 = false;
    piVar5 = (int *)(lVar2 + 0x2c70);
    do {
      if (*piVar5 == *(int *)(lVar2 + 8)) {
        bVar1 = (uint)piVar5[-4] < 2;
      }
      piVar5 = piVar5 + 0x16;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
    bVar3 = bVar1 ^ 1;
  }
  if (*(long *)(*(long *)(this + 0x288) + 0x70) != 0) {
    *(byte *)(*(long *)(*(long *)(this + 0x288) + 0x70) + 0x103) = bVar3;
  }
  return;
}
