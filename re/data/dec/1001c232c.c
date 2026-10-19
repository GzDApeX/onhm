// ==== Init @ 1001c232c ====

/* DlgAuction::Init() */

void __thiscall DlgAuction::Init(DlgAuction *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  CPageBid *this_00;
  CPageAuction *this_01;
  CPageAuctionList *this_02;
  undefined8 *puVar3;
  long *plVar4;
  long lVar5;
  
  *(uint *)(this + 0x128) = *(uint *)(this + 0x128) | 0xf0;
  puVar1 = PTR_s_instance_100f7db78;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnClose",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2b0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btnBid",*(character **)(this + 8));
  *(undefined8 *)(this + 0x290) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btnAuction",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x298) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btnBidList",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2a0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btnAuctionList",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2a8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"textBid",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x270) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"textAuction",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x278) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"textBidList",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x280) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"textAuctionList",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x288) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"panelBid",*(character **)(this + 8)
                        );
  *(undefined8 *)(this + 0x2b8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"panelAuction",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2c0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"panelAuctionList",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2c8) = uVar2;
  this_00 = operator_new(0x11a8);
  CPageBid::CPageBid(this_00);
  *(CPageBid **)(this + 600) = this_00;
  this_01 = operator_new(0x8b0);
  CPageAuction::CPageAuction(this_01);
  *(CPageAuction **)(this + 0x260) = this_01;
  this_02 = operator_new(0x670);
  CPageAuctionList::CPageAuctionList(this_02);
  *(CPageAuctionList **)(this + 0x268) = this_02;
  CPageBid::Init(*(CPageBid **)(this + 600),*(character **)(this + 0x2b8));
  puVar3 = operator_new(0x20);
  *puVar3 = &PTR_FUN_100e7db18;
  puVar3[1] = QueryCallback;
  puVar3[2] = 0;
  puVar3[3] = this;
  lVar5 = *(long *)(this + 600);
  plVar4 = *(long **)(lVar5 + 0x1190);
  if (plVar4 != (long *)0x0) {
    (**(code **)(*plVar4 + 8))();
  }
  *(undefined8 **)(lVar5 + 0x1190) = puVar3;
  CPageAuction::Init(*(CPageAuction **)(this + 0x260),*(character **)(this + 0x2c0));
  CPageAuctionList::Init(*(CPageAuctionList **)(this + 0x268),*(character **)(this + 0x2c8));
  puVar3 = operator_new(0x20);
  *puVar3 = &PTR_FUN_100e7db18;
  puVar3[1] = QueryCallback;
  puVar3[2] = 0;
  puVar3[3] = this;
  lVar5 = *(long *)(this + 0x268);
  plVar4 = *(long **)(lVar5 + 0x668);
  if (plVar4 != (long *)0x0) {
    (**(code **)(*plVar4 + 8))();
  }
  *(undefined8 **)(lVar5 + 0x668) = puVar3;
  (**(code **)(*(long *)this + 0xd0))(this);
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 0;
  *(undefined8 *)(this + 0x148) = *(undefined8 *)(this + 0x2b0);
  *(undefined8 *)(this + 0x3b8) = *(undefined8 *)(this + 0x268);
  *(undefined8 *)(this + 0x3b0) = *(undefined8 *)(this + 0x260);
  *(undefined8 *)(this + 0x3a8) = *(undefined8 *)(this + 600);
  *(undefined8 *)(this + 0x3c0) = *(undefined8 *)(this + 0x268);
  return;
}
