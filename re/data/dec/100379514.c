// ==== CPageAuctionList @ 100379514 ====

/* CPageAuctionList::CPageAuctionList() */

CPageAuctionList * __thiscall CPageAuctionList::CPageAuctionList(CPageAuctionList *this)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)
           DlgBase::DlgBase((DlgBase *)this,(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *puVar1 = &PTR_ShowEffectFinish_100e90910;
  puVar1[0x4b] = &PTR_FUN_100e90a98;
  puVar1[0x58] = 0;
  puVar1[0x67] = 0;
  *(undefined4 *)(puVar1 + 0x68) = 0;
  DlgBase::DlgBase((DlgBase *)(puVar1 + 0x69),(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *(undefined ***)(this + 0x348) = &PTR_ShowEffectFinish_100e90ae8;
  *(undefined8 *)(this + 0x5d8) = 0;
  *(undefined8 *)(this + 0x5d0) = 0;
  *(undefined8 *)(this + 0x5b0) = 0;
  *(undefined8 *)(this + 0x5a8) = 0;
  *(undefined8 *)(this + 0x5c0) = 0;
  *(undefined8 *)(this + 0x5b8) = 0;
  *(CPageAuctionList **)(this + 0x5c8) = this + 0x5d0;
  *(undefined2 *)(this + 0x5e0) = 0;
  *(undefined8 *)(this + 0x5e4) = 0;
  *(undefined8 *)(this + 0x5f4) = 0;
  *(undefined8 *)(this + 0x5ec) = 0;
  *(undefined8 *)(this + 0x618) = 0;
  *(undefined8 *)(this + 0x610) = 0;
  *(undefined8 *)(this + 0x628) = 0;
  *(undefined8 *)(this + 0x620) = 0;
  *(undefined8 *)(this + 0x638) = 0;
  *(undefined8 *)(this + 0x630) = 0;
  *(undefined8 *)(this + 0x640) = 0;
  *(undefined8 *)(this + 0x658) = 0x100000001;
  this[0x660] = (CPageAuctionList)0x1;
  *(undefined4 *)(this + 0x664) = 0;
  *(undefined8 *)(this + 0x668) = 0;
  return this;
}
