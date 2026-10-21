// ==== Claim @ 1000521b0 ====

/* PersonalLoot::Claim() */

void PersonalLoot::Claim(void)

{
  undefined8 *puVar1;
  
  puVar1 = DAT_100fdb550;
  do {
    if (puVar1 == (undefined8 *)0x0) {
      return;
    }
    while ((ulong)puVar1[4] <= DAT_100fdb5d8) {
      if (DAT_100fdb5d8 <= (ulong)puVar1[4]) {
        if (DAT_100fdb5e0 != '\x01' || (undefined8 **)puVar1 == &DAT_100fdb550) {
          return;
        }
        if (*(char *)((long)puVar1 + 0x4b) != '\x01') {
          return;
        }
        if (*(char *)(puVar1 + 9) != '\x01') {
          return;
        }
        if (puVar1[6] == 0) {
          return;
        }
        if ((*(byte *)((long)puVar1 + 0x4d) & 1) != 0) {
          return;
        }
        if ((*(byte *)((long)puVar1 + 0x4e) & 1) != 0) {
          return;
        }
        if (*(char *)((long)puVar1 + 0xf3) != '\0') {
          return;
        }
        if (*(char *)(puVar1 + 10) != '\x01') {
          return;
        }
        if ((puVar1[0xc] == puVar1[0xd]) && (*(int *)((long)puVar1 + 0x44) == 0)) {
          return;
        }
        *(undefined1 *)((long)puVar1 + 0x4d) = 1;
        *(undefined1 *)((long)puVar1 + 0xf3) = 1;
        puVar1[0x22] = 0;
        CGameSession::SendPersonalLoot
                  (*(CGameSession **)PTR_s_instance_100f7da70,'\x05',DAT_100fdb5d8,puVar1[6],
                   *(uint *)((long)puVar1 + 0x54),0,0);
        RefreshPersonalLootUI(false);
        return;
      }
      puVar1 = (undefined8 *)puVar1[1];
      if (puVar1 == (undefined8 *)0x0) {
        return;
      }
    }
    puVar1 = (undefined8 *)*puVar1;
  } while( true );
}
