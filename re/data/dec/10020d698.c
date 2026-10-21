// ==== DlgDuel @ 10020d698 ====

/* DlgDuel::DlgDuel() */

void __thiscall DlgDuel::DlgDuel(DlgDuel *this)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)
           DlgBase::DlgBase((DlgBase *)this,(BaseMenu *)0x0,(char *)0x0,(DlgBase *)0x0);
  *puVar1 = &PTR_ShowEffectFinish_100e80a28;
  puVar1[0x4d] = 0;
  *(undefined4 *)((long)puVar1 + 0x256) = 0;
  return;
}
