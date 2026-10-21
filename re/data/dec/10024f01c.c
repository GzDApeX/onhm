// ==== Reset @ 10024f01c ====

/* DlgLeaderBoard::Reset() */

void __thiscall DlgLeaderBoard::Reset(DlgLeaderBoard *this)

{
  FUN_10024f0bc(*(undefined8 *)(this + 0x260));
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x70);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0xe0);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x150);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x1c0);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x230);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x2a0);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x310);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x380);
  FUN_10024f0bc(*(long *)(this + 0x260) + 0x3f0);
  ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),0);
  ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
  return;
}
