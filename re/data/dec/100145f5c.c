// ==== ShowStaticObjectInfo @ 100145f5c ====

/* StaticObject::ShowStaticObjectInfo() */

void __thiscall StaticObject::ShowStaticObjectInfo(StaticObject *this)

{
  undefined *puVar1;
  int iVar2;
  CTableCache *pCVar3;
  long *plVar4;
  int local_50;
  undefined1 auStack_4c [4];
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  
  if (*(int *)(this + 0x64c) == 2) {
    if (0 < *(int *)(this + 0x650)) {
      pCVar3 = DatabaseMgr::GetTable<StaticObjectGuidepost>
                         (*(DatabaseMgr **)PTR_s_instance_100f7da60);
      FUN_100146f64(auStack_4c);
      iVar2 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,*(undefined4 *)(this + 0x650),auStack_4c)
      ;
      puVar1 = PTR_s_instance_100f7db78;
      if ((iVar2 != 0) &&
         (*(DlgRoadBoard **)(*(long *)PTR_s_instance_100f7db78 + 0x378) != (DlgRoadBoard *)0x0)) {
        DlgRoadBoard::ClearItem(*(DlgRoadBoard **)(*(long *)PTR_s_instance_100f7db78 + 0x378));
        local_50 = local_48;
        if (local_48 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_44;
        if (local_44 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_40;
        if (local_40 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_3c;
        if (local_3c != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_38;
        if (local_38 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_34;
        if (local_34 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_30;
        if (local_30 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_2c;
        if (local_2c != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_28;
        if (local_28 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        local_50 = local_24;
        if (local_24 != 0) {
          DlgRoadBoard::AddItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378),(CityData *)&local_50);
        }
        DlgRoadBoard::UpdateItem(*(DlgRoadBoard **)(*(long *)puVar1 + 0x378));
        plVar4 = *(long **)(*(long *)puVar1 + 0x378);
        plVar4[0x1b] = *(long *)(this + 8);
        (**(code **)(*plVar4 + 0x88))(plVar4,1,1);
      }
    }
  }
  return;
}
