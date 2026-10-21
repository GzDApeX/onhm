// ==== Reroll @ 1000522b4 ====

/* PersonalLoot::Reroll() */

undefined8 PersonalLoot::Reroll(void)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  if ((DAT_100fdb560 & 1) != 0) {
    return 0;
  }
  puVar3 = DAT_100fdb550;
  if (DAT_100fdb550 != (undefined8 *)0x0) {
    while( true ) {
      while (DAT_100fdb5d8 < (ulong)puVar3[4]) {
        puVar3 = (undefined8 *)*puVar3;
        if (puVar3 == (undefined8 *)0x0) {
          return 1;
        }
      }
      if (DAT_100fdb5d8 <= (ulong)puVar3[4]) break;
      puVar1 = puVar3 + 1;
      puVar3 = (undefined8 *)*puVar1;
      if ((undefined8 *)*puVar1 == (undefined8 *)0x0) {
        return 1;
      }
    }
    if (DAT_100fdb5e0 != '\x01' || (undefined8 **)puVar3 == &DAT_100fdb550) {
      return 1;
    }
    uVar2 = 1;
    if (((((((*(int *)((long)puVar3 + 0xf1) == 0x1000000) && (*(int *)(puVar3 + 0x1f) == 0x1e)) &&
           (*(uint *)((long)puVar3 + 0x54) != 0)) &&
          ((puVar3[6] != 0 && ((*(byte *)(puVar3 + 0x1e) & *(byte *)((long)puVar3 + 0x4b) & 1) != 0)
           ))) && (((*(byte *)(puVar3 + 10) & 1) != 0 &&
                   ((*(char *)(puVar3 + 9) == '\x01' && ((*(byte *)(puVar3 + 0xf) & 1) == 0)))))) &&
        ((*(byte *)((long)puVar3 + 0x4d) & 1) == 0)) &&
       (((*(byte *)((long)puVar3 + 0x4e) & 1) == 0 &&
        ((puVar3[0xc] != puVar3[0xd] || (*(int *)((long)puVar3 + 0x44) != 0)))))) {
      *(undefined1 *)((long)puVar3 + 0x4d) = 1;
      *(undefined1 *)((long)puVar3 + 0xf3) = 2;
      puVar3[0x22] = 0;
      CGameSession::SendPersonalLoot
                (*(CGameSession **)PTR_s_instance_100f7da70,'\a',DAT_100fdb5d8,puVar3[6],
                 *(uint *)((long)puVar3 + 0x54),0,0);
      RefreshPersonalLootUI(false);
      uVar2 = 2;
    }
    return uVar2;
  }
  return 1;
}
