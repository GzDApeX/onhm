// ==== Reset @ 10028a1d8 ====

/* DlgPVPTopList::Reset() */

void __thiscall DlgPVPTopList::Reset(DlgPVPTopList *this)

{
  FUN_100289a18(*(undefined8 *)(this + 0x260));
  FUN_100289a18(*(long *)(this + 0x260) + 0x58);
  FUN_100289a18(*(long *)(this + 0x260) + 0xb0);
  FUN_100289a18(*(long *)(this + 0x260) + 0x108);
  FUN_100289a18(*(long *)(this + 0x260) + 0x160);
  FUN_100289a18(*(long *)(this + 0x260) + 0x1b8);
  FUN_100289a18(*(long *)(this + 0x260) + 0x210);
  FUN_100289a18(*(long *)(this + 0x260) + 0x268);
  ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),0);
  ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
  FUN_100289a18(this + 0x278);
  return;
}
