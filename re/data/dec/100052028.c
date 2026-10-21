// ==== Open @ 100052028 ====

/* PersonalLoot::Open(unsigned long long) */

void PersonalLoot::Open(ulonglong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar1 = DAT_100fdb550;
  if (DAT_100fdb550 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    do {
      while ((ulong)puVar1[4] <= param_1) {
        if (param_1 <= (ulong)puVar1[4]) {
          puVar2 = (undefined8 *)0x0;
          if ((undefined8 **)puVar1 != &DAT_100fdb550) {
            puVar2 = puVar1 + 5;
          }
          goto LAB_100052078;
        }
        puVar1 = (undefined8 *)puVar1[1];
        if (puVar1 == (undefined8 *)0x0) {
          puVar2 = (undefined8 *)0x0;
          goto LAB_100052078;
        }
      }
      puVar1 = (undefined8 *)*puVar1;
      puVar2 = (undefined8 *)0x0;
    } while (puVar1 != (undefined8 *)0x0);
  }
LAB_100052078:
  if ((((DAT_100fdb5e0 == '\x01') && (DAT_100fdb5d8 == param_1 && puVar2 != (undefined8 *)0x0)) &&
      (*(char *)((long)puVar2 + 0x23) == '\x01')) &&
     ((*(char *)(puVar2 + 4) == '\x01' && (DAT_100fdb5e8 == 0)))) {
    DAT_100fdb5f8 = 0;
    DAT_100f83940 = 2;
    DAT_100fdb60c = 0;
    DAT_100fdb5e8 = param_1;
    CGameSession::SendPersonalLoot
              (*(CGameSession **)PTR_s_instance_100f7da70,'\x02',param_1,puVar2[1],0,0,0);
    return;
  }
  return;
}
