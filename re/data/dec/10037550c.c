// ==== CPageAuction @ 10037550c ====

/* CPageAuction::CPageAuction() */

CPageAuction * __thiscall CPageAuction::CPageAuction(CPageAuction *this)

{
  long lVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)
           DlgBase::DlgBase((DlgBase *)this,(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *puVar2 = &PTR_ShowEffectFinish_100e904f0;
  puVar2[0x4b] = &PTR_FUN_100e90678;
  puVar2[0x62] = 0;
  puVar2[100] = 0;
  puVar2[99] = 0;
  puVar2[0x5d] = 0;
  puVar2[0x5c] = 0;
  puVar2[0x5f] = 0;
  puVar2[0x5e] = 0;
  puVar2[0x60] = 0;
  *(undefined1 *)(puVar2 + 0x65) = 1;
  lVar1 = 0;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    lVar1 = *(long *)PTR_s_instance_100f7db78 + 8;
  }
  puVar2[0x61] = lVar1;
  puVar2[0x5b] = &PTR_FUN_100e807e8;
  puVar2[0x67] = 0;
  puVar2[0x66] = 0;
  puVar2[0x6f] = 0;
  puVar2[0x71] = 0;
  puVar2[0x70] = 0;
  puVar2[0x6d] = 0;
  puVar2[0x6a] = 0;
  puVar2[0x69] = 0;
  puVar2[0x6c] = 0;
  puVar2[0x6b] = 0;
  *(undefined1 *)(puVar2 + 0x72) = 1;
  puVar2[0x6e] = lVar1;
  puVar2[0x68] = &PTR_FUN_100e807e8;
  puVar2[0x81] = 0;
  puVar2[0x80] = 0;
  puVar2[0x83] = 0;
  puVar2[0x82] = 0;
  puVar2[0x85] = 0;
  puVar2[0x84] = 0;
  puVar2[0x87] = 0;
  puVar2[0x86] = 0;
  puVar2[0x89] = 0;
  puVar2[0x88] = 0;
  puVar2[0x8b] = 0;
  puVar2[0x8a] = 0;
  *(undefined8 *)((long)puVar2 + 0x464) = 0;
  *(undefined8 *)((long)puVar2 + 0x45c) = 0;
  puVar2[0x75] = 0;
  puVar2[0x74] = 0;
  puVar2[0x73] = 0;
  puVar2[0x78] = 0;
  puVar2[0x77] = 0;
  *(undefined4 *)((long)puVar2 + 0x46c) = 0x3f800000;
  puVar2[0x90] = 0;
  puVar2[0x8f] = 0;
  puVar2[0x8e] = 0;
  Item::Item((Item *)(puVar2 + 0x91));
  *(undefined4 *)(this + 0x5a8) = 0;
  *(undefined8 *)(this + 0x590) = 0;
  *(undefined8 *)(this + 0x588) = 0;
  *(undefined8 *)(this + 0x5a0) = 0;
  *(undefined8 *)(this + 0x598) = 0;
  DlgBase::DlgBase((DlgBase *)(this + 0x5b0),(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *(undefined ***)(this + 0x5b0) = &PTR_ShowEffectFinish_100e906c8;
  *(undefined8 *)(this + 0x828) = 0;
  *(undefined8 *)(this + 0x838) = 0;
  *(undefined8 *)(this + 0x830) = 0;
  *(CPageAuction **)(this + 0x820) = this + 0x828;
  *(undefined8 *)(this + 0x848) = 0;
  *(undefined8 *)(this + 0x840) = 0;
  MenuUI::CAuctionTimeData::CAuctionTimeData((CAuctionTimeData *)(this + 0x850));
  *(undefined4 *)(this + 0x870) = 0;
  *(undefined8 *)(this + 0x878) = 0;
  *(undefined4 *)(this + 0x89c) = 0;
  *(undefined8 *)(this + 0x88c) = 0;
  *(undefined8 *)(this + 0x894) = 0;
  *(undefined8 *)(this + 0x884) = 0;
  return this;
}
