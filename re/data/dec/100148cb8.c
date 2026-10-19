// ==== GetMemberInfoByIndex @ 100148cb8 ====

/* Team::GetMemberInfoByIndex(unsigned int) const */

Team * __thiscall Team::GetMemberInfoByIndex(Team *this,uint param_1)

{
  Team *pTVar1;
  Team *pTVar2;
  ulong uVar3;
  
  if ((ulong)param_1 < (ulong)(*(long *)(this + 0x50) - *(long *)(this + 0x48) >> 3)) {
    pTVar2 = *(Team **)(this + 0x38);
    if (pTVar2 != (Team *)0x0) {
      uVar3 = *(ulong *)(*(long *)(this + 0x48) + (ulong)param_1 * 8);
      do {
        while (*(ulong *)(pTVar2 + 0x20) <= uVar3) {
          if (uVar3 <= *(ulong *)(pTVar2 + 0x20)) {
            pTVar1 = (Team *)0x0;
            if (pTVar2 != this + 0x38) {
              pTVar1 = pTVar2 + 0x28;
            }
            return pTVar1;
          }
          pTVar2 = *(Team **)(pTVar2 + 8);
          if (pTVar2 == (Team *)0x0) {
            return (Team *)0x0;
          }
        }
        pTVar2 = *(Team **)pTVar2;
      } while (pTVar2 != (Team *)0x0);
    }
  }
  return (Team *)0x0;
}
