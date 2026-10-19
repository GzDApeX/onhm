// ==== UpdateSocialInfo @ 10021af5c ====

/* DlgFriendList::UpdateSocialInfo() */

void __thiscall DlgFriendList::UpdateSocialInfo(DlgFriendList *this)

{
  int iVar1;
  Hero *this_00;
  undefined8 *puVar2;
  int iVar3;
  undefined8 local_a0;
  void *pvStack_98;
  undefined8 uStack_90;
  long lStack_88;
  undefined1 local_80;
  undefined4 local_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined8 local_6c;
  int iStack_64;
  undefined1 uStack_60;
  undefined1 uStack_5f;
  undefined2 uStack_5e;
  undefined2 uStack_5c;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 != (Hero *)0x0) {
    iVar1 = Hero::SocialGetCount(this_00,true);
    FUN_10021ce18(this + 0x308);
    if (0 < iVar1) {
      iVar3 = 0;
      do {
        puVar2 = (undefined8 *)Hero::SocialGetByIndex(this_00,iVar3,true);
        if (puVar2 != (undefined8 *)0x0) {
          local_58 = (void *)0x0;
          uStack_50 = 0;
          local_48 = 0;
          pvStack_98 = (void *)0x0;
          local_a0 = 0;
          lStack_88 = 0;
          uStack_90 = 0;
          local_80 = 0;
          uStack_74 = 0;
          uStack_70 = 0;
          local_7c = 0;
          uStack_78 = 0;
          iStack_64 = 0;
          uStack_60 = 0;
          uStack_5f = 0;
          uStack_5e = 0;
          local_6c = 0;
          uStack_5c = 0;
          if (&local_a0 != puVar2) {
            local_a0 = *puVar2;
            local_80 = *(undefined1 *)(puVar2 + 4);
            local_7c = *(undefined4 *)((long)puVar2 + 0x24);
            std::string::operator=((string *)&pvStack_98,(string *)(puVar2 + 1));
            std::string::operator=((string *)&uStack_78,(string *)(puVar2 + 5));
            uStack_60 = *(undefined1 *)(puVar2 + 8);
            uStack_5e = (undefined2)*(undefined4 *)((long)puVar2 + 0x42);
            uStack_5c = (undefined2)((uint)*(undefined4 *)((long)puVar2 + 0x42) >> 0x10);
            std::string::operator=((string *)&local_58,(string *)(puVar2 + 9));
            uStack_5f = *(undefined1 *)((long)puVar2 + 0x41);
          }
          AddItem(this,&local_a0,0,0);
          if (local_48 < 0) {
            operator_delete(local_58);
          }
          if (iStack_64 < 0) {
            operator_delete((void *)CONCAT44(uStack_74,uStack_78));
          }
          if (lStack_88 < 0) {
            operator_delete(pvStack_98);
          }
        }
        iVar3 = iVar3 + 1;
      } while (iVar1 != iVar3);
    }
    iVar1 = Hero::SocialGetCount(this_00,false);
    FUN_10021ce18(this + 0x338);
    if (0 < iVar1) {
      iVar3 = 0;
      do {
        puVar2 = (undefined8 *)Hero::SocialGetByIndex(this_00,iVar3,false);
        if (puVar2 != (undefined8 *)0x0) {
          local_58 = (void *)0x0;
          uStack_50 = 0;
          local_48 = 0;
          pvStack_98 = (void *)0x0;
          local_a0 = 0;
          lStack_88 = 0;
          uStack_90 = 0;
          local_80 = 0;
          uStack_74 = 0;
          uStack_70 = 0;
          local_7c = 0;
          uStack_78 = 0;
          iStack_64 = 0;
          uStack_60 = 0;
          uStack_5f = 0;
          uStack_5e = 0;
          local_6c = 0;
          uStack_5c = 0;
          if (&local_a0 != puVar2) {
            local_a0 = *puVar2;
            local_80 = *(undefined1 *)(puVar2 + 4);
            local_7c = *(undefined4 *)((long)puVar2 + 0x24);
            std::string::operator=((string *)&pvStack_98,(string *)(puVar2 + 1));
            std::string::operator=((string *)&uStack_78,(string *)(puVar2 + 5));
            uStack_60 = *(undefined1 *)(puVar2 + 8);
            uStack_5e = (undefined2)*(undefined4 *)((long)puVar2 + 0x42);
            uStack_5c = (undefined2)((uint)*(undefined4 *)((long)puVar2 + 0x42) >> 0x10);
            std::string::operator=((string *)&local_58,(string *)(puVar2 + 9));
            uStack_5f = *(undefined1 *)((long)puVar2 + 0x41);
          }
          AddItem(this,&local_a0,2,0);
          if (local_48 < 0) {
            operator_delete(local_58);
          }
          if (iStack_64 < 0) {
            operator_delete((void *)CONCAT44(uStack_74,uStack_78));
          }
          if (lStack_88 < 0) {
            operator_delete(pvStack_98);
          }
        }
        iVar3 = iVar3 + 1;
      } while (iVar1 != iVar3);
    }
  }
  return;
}
