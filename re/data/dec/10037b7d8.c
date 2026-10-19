// ==== ClearData @ 10037b7d8 ====

/* CPageAuctionList::ClearData() */

void __thiscall CPageAuctionList::ClearData(CPageAuctionList *this)

{
  *(undefined8 *)(this + 0x658) = 0x100000001;
  this[0x660] = (CPageAuctionList)0x1;
  FUN_10037a4c4(this + 0x348);
  *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 0;
  if (*(long *)(this + 0x2c0) != 0) {
    *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
    *(undefined8 *)(this + 0x2c0) = 0;
  }
  return;
}
