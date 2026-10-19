// ==== CPageBid @ 10037c660 ====

/* CPageBid::CPageBid() */

CPageBid * __thiscall CPageBid::CPageBid(CPageBid *this)

{
  long lVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)
           DlgBase::DlgBase((DlgBase *)this,(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *puVar2 = &PTR_ShowEffectFinish_100e90d48;
  puVar2[0x4b] = &PTR_FUN_100e90ed0;
  puVar2[0x6b] = 0;
  puVar2[0x7a] = 0;
  *(undefined4 *)(puVar2 + 0x7b) = 0;
  puVar2[0x83] = 0;
  puVar2[0x85] = 0;
  puVar2[0x84] = 0;
  puVar2[0x7e] = 0;
  puVar2[0x7d] = 0;
  puVar2[0x80] = 0;
  puVar2[0x7f] = 0;
  puVar2[0x81] = 0;
  *(undefined1 *)(puVar2 + 0x86) = 1;
  lVar1 = 0;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    lVar1 = *(long *)PTR_s_instance_100f7db78 + 8;
  }
  puVar2[0x82] = lVar1;
  puVar2[0x7c] = &PTR_FUN_100e807e8;
  puVar2[0x88] = 0;
  puVar2[0x87] = 0;
  puVar2[0x91] = 0;
  puVar2[0x90] = 0;
  puVar2[0x92] = 0;
  puVar2[0x8b] = 0;
  puVar2[0x8a] = 0;
  puVar2[0x8d] = 0;
  puVar2[0x8c] = 0;
  puVar2[0x8e] = 0;
  *(undefined1 *)(puVar2 + 0x93) = 1;
  puVar2[0x8f] = lVar1;
  puVar2[0x89] = &PTR_FUN_100e807e8;
  puVar2[0x95] = 0;
  puVar2[0x94] = 0;
  DlgBase::DlgBase((DlgBase *)(puVar2 + 0x96),(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *(undefined ***)(this + 0x4b0) = &PTR_ShowEffectFinish_100e90f20;
  *(undefined8 *)(this + 0x740) = 0;
  *(undefined8 *)(this + 0x738) = 0;
  *(undefined8 *)(this + 0x718) = 0;
  *(undefined8 *)(this + 0x710) = 0;
  *(undefined8 *)(this + 0x728) = 0;
  *(undefined8 *)(this + 0x720) = 0;
  *(CPageBid **)(this + 0x730) = this + 0x738;
  *(undefined2 *)(this + 0x748) = 0;
  *(undefined8 *)(this + 0x74c) = 0;
  *(undefined8 *)(this + 0x75c) = 0;
  *(undefined8 *)(this + 0x754) = 0;
  *(undefined8 *)(this + 0x7a8) = 0;
  *(undefined8 *)(this + 0x780) = 0;
  *(undefined8 *)(this + 0x778) = 0;
  *(undefined8 *)(this + 0x790) = 0;
  *(undefined8 *)(this + 0x788) = 0;
  *(undefined8 *)(this + 0x7a0) = 0;
  *(undefined8 *)(this + 0x798) = 0;
  *(undefined8 *)(this + 0x7e8) = 0;
  *(undefined8 *)(this + 2000) = 0;
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 0x7e0) = 0;
  *(undefined8 *)(this + 0x7d8) = 0;
  *(undefined8 *)(this + 0x7f0) = DAT_100d0fd78;
  this[0x7f8] = (CPageBid)0x1;
  *(undefined8 *)(this + 0x810) = 0;
  *(undefined8 *)(this + 0x808) = 0;
  *(undefined8 *)(this + 0x800) = 0;
  DlgBase::DlgBase((DlgBase *)(this + 0x818),(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *(undefined ***)(this + 0x818) = &PTR_ShowEffectFinish_100e910b8;
  *(undefined8 *)(this + 0xa90) = 0;
  *(undefined8 *)(this + 0xaa0) = 0;
  *(undefined8 *)(this + 0xa98) = 0;
  *(CPageBid **)(this + 0xa88) = this + 0xa90;
  *(undefined8 *)(this + 0xab0) = 0;
  *(undefined8 *)(this + 0xaa8) = 0;
  MenuUI::CBidQualityData::CBidQualityData((CBidQualityData *)(this + 0xab8));
  *(undefined4 *)(this + 0xad8) = 0;
  *(undefined8 *)(this + 0xae0) = 0;
  DlgBase::DlgBase((DlgBase *)(this + 0xae8),(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *(undefined ***)(this + 0xae8) = &PTR_ShowEffectFinish_100e91250;
  *(undefined8 *)(this + 0xd60) = 0;
  *(undefined8 *)(this + 0xd70) = 0;
  *(undefined8 *)(this + 0xd68) = 0;
  *(CPageBid **)(this + 0xd58) = this + 0xd60;
  *(undefined8 *)(this + 0xd80) = 0;
  *(undefined8 *)(this + 0xd78) = 0;
  MenuUI::CBidTypeData::CBidTypeData((CBidTypeData *)(this + 0xd88));
  *(undefined4 *)(this + 0xda8) = 0;
  *(undefined8 *)(this + 0xdb0) = 0;
  DlgBase::DlgBase((DlgBase *)(this + 0xdb8),(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *(undefined ***)(this + 0xdb8) = &PTR_ShowEffectFinish_100e913e8;
  *(undefined8 *)(this + 0x1030) = 0;
  *(undefined8 *)(this + 0x1040) = 0;
  *(undefined8 *)(this + 0x1038) = 0;
  *(CPageBid **)(this + 0x1028) = this + 0x1030;
  *(undefined8 *)(this + 0x1050) = 0;
  *(undefined8 *)(this + 0x1048) = 0;
  MenuUI::CBidSubTypeData::CBidSubTypeData((CBidSubTypeData *)(this + 0x1058));
  *(undefined4 *)(this + 0x1180) = 0;
  *(undefined8 *)(this + 0x1190) = 0;
  *(undefined8 *)(this + 0x1188) = 0;
  return this;
}
