// ==== Discover @ 100051a10 ====

/* PersonalLoot::Discover(Creature*, int) */

void PersonalLoot::Discover(Creature *param_1,int param_2)

{
  int iVar1;
  long lVar2;
  LocatableObject *this;
  float fVar3;
  undefined8 local_48;
  undefined1 uStack_39;
  undefined8 *local_38;
  
  if ((param_1 != (Creature *)0x0) && (DAT_100fdb5e0 != '\0')) {
    iVar1 = (**(code **)(*(long *)param_1 + 0x240))();
    if ((iVar1 == 0) || (param_1[0xe0] == (Creature)0x1)) {
      local_38 = *(undefined8 **)(param_1 + 8);
      if (DAT_100fdb5f0 == local_38) {
        DAT_100fdb5f0 = (undefined8 *)0x0;
      }
      FUN_100056ca0(&DAT_100fdb548,&local_38);
      if (DAT_100fdb5e8 == local_38) {
        DAT_100fdb5e8 = (undefined8 *)0x0;
        DAT_100f83940 = 0xffffffff;
      }
      if (DAT_100fdb5d8 == local_38) {
        DAT_100fdb5d8 = (undefined8 *)0x0;
        DAT_100fdb5fa = 0;
        RefreshPersonalLootUI(false);
      }
    }
    else if (*(int *)(param_1 + 0x760) - 0xef8U < 0xd &&
             (1 << (ulong)(*(int *)(param_1 + 0x760) - 0xef8U & 0x1f) & 0x1809U) != 0) {
      local_48 = *(undefined8 *)(param_1 + 8);
      local_38 = &local_48;
      lVar2 = FUN_100056b60(&DAT_100fdb548,&DAT_100fdb548,&DAT_100d09708,&local_38,&uStack_39);
      *(int *)(lVar2 + 0x108) = *(int *)(lVar2 + 0x108) + param_2;
      this = (LocatableObject *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if ((((this != (LocatableObject *)0x0) &&
           (fVar3 = (float)LocatableObject::GetDistanceFrom(this,(LocatableObject *)param_1),
           fVar3 < 58.0)) && (*(long *)(lVar2 + 0x30) == 0)) &&
         ((*(int *)(lVar2 + 0x10c) < 3 && (4999 < *(int *)(lVar2 + 0x108))))) {
        *(undefined4 *)(lVar2 + 0x108) = 0;
        *(int *)(lVar2 + 0x10c) = *(int *)(lVar2 + 0x10c) + 1;
        *(undefined1 *)(lVar2 + 0x118) = 1;
        CGameSession::SendPersonalLoot
                  (*(CGameSession **)PTR_s_instance_100f7da70,'\x03',*(ulonglong *)(param_1 + 8),0,0
                   ,0,0);
      }
    }
  }
  return;
}
