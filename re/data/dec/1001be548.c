// ==== ShowMapTeleport @ 1001be548 ====

/* DlgAreaMap::ShowMapTeleport() */

void __thiscall DlgAreaMap::ShowMapTeleport(DlgAreaMap *this)

{
  uint uVar1;
  bool bVar2;
  uint *puVar3;
  undefined4 *puVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  undefined4 local_64;
  undefined4 **local_60;
  undefined4 *puStack_58;
  DlgAreaMap *local_50;
  undefined4 *local_48;
  
  if ((*(long *)PTR_s_instance_100f7dbc0 != 0) &&
     (puVar3 = *(uint **)(*(long *)PTR_s_instance_100f7dbc0 + 0x38), puVar3 != (uint *)0x0)) {
    uVar1 = *puVar3;
    *(undefined4 *)(this + 0x510) = 2;
    InitCurZone(this,uVar1,2);
    *(undefined4 **)(this + 0x490) = *(undefined4 **)(this + 0x488);
    lVar5 = *(long *)(this + 0x4e8);
    if (*(long *)(this + 0x4f0) != lVar5) {
      puVar4 = *(undefined4 **)(this + 0x488);
      uVar6 = 0;
      uVar7 = 1;
      do {
        local_64 = *(undefined4 *)(lVar5 + uVar6 * 4);
        local_60 = &local_48;
        puStack_58 = &local_64;
        local_50 = this + 0x488;
        local_48 = puVar4;
        if (puVar4 < *(undefined4 **)(this + 0x498)) {
          *puVar4 = local_64;
          puVar4 = puVar4 + 1;
        }
        else {
          FUN_10001aedc(&local_60);
          puVar4 = local_48;
        }
        *(undefined4 **)(this + 0x490) = puVar4;
        lVar5 = *(long *)(this + 0x4e8);
        bVar2 = uVar7 < (ulong)(*(long *)(this + 0x4f0) - lVar5 >> 2);
        uVar6 = uVar7;
        uVar7 = (ulong)((int)uVar7 + 1);
      } while (bVar2);
      SetMaskedZoneIndicators(this);
    }
    if (*(long *)(this + 0x2f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 0;
    }
    (**(code **)(*(long *)this + 0xd0))(this);
    (**(code **)(*(long *)this + 0x88))(this,1,1);
  }
  return;
}
