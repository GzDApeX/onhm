// ==== Reset @ 10005130c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* PersonalLoot::Reset() */

void PersonalLoot::Reset(void)

{
  long *plVar1;
  long lVar2;
  undefined8 *local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined6 uStack_38;
  undefined2 local_32;
  undefined6 uStack_30;
  undefined1 *local_28;
  
  DAT_100fdb5f0 = 0;
  DAT_100fdb5f8 = 0;
  local_60 = &DAT_100fdb490;
  FUN_10000b79c(&local_60,DAT_100fdb490);
  DAT_100fdb490 = 0;
  DAT_100fdb488 = &DAT_100fdb490;
  DAT_100fdb498 = 0;
  local_60 = &DAT_100fdb4a8;
  FUN_10000b79c(&local_60,DAT_100fdb4a8);
  DAT_100fdb4a8 = 0;
  DAT_100fdb4a0 = &DAT_100fdb4a8;
  DAT_100fdb4b0 = 0;
  DAT_100fdb5e0 = 0;
  DAT_100fdb5f9 = 0;
  DAT_100fdb5fa = 0;
  DAT_100fdb5d8 = 0;
  DAT_100fdb5e8 = 0;
  DAT_100f83940 = 0xffffffff;
  local_60 = &DAT_100fdb550;
  FUN_100056a78(&local_60,DAT_100fdb550);
  DAT_100fdb550 = 0;
  DAT_100fdb548 = &DAT_100fdb550;
  DAT_100fdb558 = 0;
  DAT_100fdb560 = 0;
  local_60 = &DAT_100fdb570;
  FUN_10000b79c(&local_60,DAT_100fdb570);
  DAT_100fdb570 = 0;
  DAT_100fdb568 = &DAT_100fdb570;
  DAT_100fdb578 = 0;
  local_48 = 0;
  uStack_40 = 0;
  uStack_30 = 0;
  uStack_38 = 0;
  local_32 = 0;
  FUN_100055aac(&DAT_100fdb580);
  _DAT_100fdb580 = 0;
  _DAT_100fdb588 = 0;
  DAT_100fdb590 = 0;
  DAT_100fdb598 = 0;
  local_58 = 0;
  uStack_50 = 0;
  local_60 = (undefined8 *)0x0;
  DAT_100fdb5a0 = 0;
  DAT_100fdb5a8._0_6_ = 0;
  DAT_100fdb5a8._6_2_ = 0;
  uRam0000000100fdb5b0 = 0;
  local_28 = (undefined1 *)&local_60;
  FUN_10005511c(&local_28);
  DAT_100fdb5c8 = DAT_100fdb5c0;
  DAT_100fdb5fb = 0;
  lVar2 = *(long *)PTR_s_instance_100f7db78;
  if (((lVar2 != 0) && (*(char *)(lVar2 + 0x7fc) == '\x01')) &&
     (plVar1 = *(long **)(lVar2 + 0x5f8), plVar1 != (long *)0x0)) {
    (**(code **)(*plVar1 + 0x88))(plVar1,0,0);
  }
  return;
}
