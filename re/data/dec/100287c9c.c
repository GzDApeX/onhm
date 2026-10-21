// ==== InitArenaBtnState @ 100287c9c ====

/* DlgPVPSetting::InitArenaBtnState() */

void __thiscall DlgPVPSetting::InitArenaBtnState(DlgPVPSetting *this)

{
  undefined4 uVar1;
  undefined8 uVar2;
  byte bVar3;
  byte bVar4;
  undefined8 uVar5;
  long lVar6;
  
  lVar6 = *(long *)PTR_s_instance_100f7db78;
  if (lVar6 == 0) {
    return;
  }
  *(undefined2 *)(this + 0x360) = 0x101;
  if (IGM::s_arena == 0) {
LAB_100287d6c:
    bVar3 = 1;
  }
  else {
    if (IGM::s_arena != 3) {
      if (IGM::s_arena == 1) {
        if (-1 < DAT_100fd75c0) {
          if (DAT_100fd75b8 == 2) {
            bVar3 = 0;
            this[0x360] = (DlgPVPSetting)0x0;
            goto LAB_100287d70;
          }
          if (DAT_100fd75b8 == 0) {
            bVar4 = 0;
            this[0x361] = (DlgPVPSetting)0x0;
            bVar3 = 1;
            goto LAB_100287d74;
          }
        }
      }
      else {
        *(undefined2 *)(this + 0x360) = 0;
      }
      goto LAB_100287d6c;
    }
    if (DAT_100fd75b8 != 2) {
      if (DAT_100fd75b8 == 0) {
        this[0x361] = (DlgPVPSetting)0x0;
        uVar5 = *(undefined8 *)(this + 0x2d8);
        uVar2 = CStringManager::GetString(0x454);
        BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
        bVar4 = 0;
        bVar3 = 1;
        goto LAB_100287d74;
      }
      goto LAB_100287d6c;
    }
    this[0x360] = (DlgPVPSetting)0x0;
    uVar5 = *(undefined8 *)(this + 0x350);
    uVar2 = CStringManager::GetString(0x454);
    BaseMenu::SetSWFText((BaseMenu *)(lVar6 + 8),uVar5,uVar2,0,0,0);
    bVar3 = 0;
  }
LAB_100287d70:
  bVar4 = 1;
LAB_100287d74:
  *(byte *)(*(long *)(this + 0x270) + 0x103) = bVar4;
  *(byte *)(*(long *)(this + 0x2e8) + 0x103) = bVar3;
  *(byte *)(*(long *)(this + 0x280) + 0x103) = bVar4;
  *(byte *)(*(long *)(this + 0x2d0) + 0x103) = bVar4 ^ 1;
  *(byte *)(*(long *)(this + 0x2f8) + 0x103) = bVar3;
  *(byte *)(*(long *)(this + 0x348) + 0x103) = bVar3 ^ 1;
  uVar1 = 0;
  if (this[0x360] == (DlgPVPSetting)0x0) {
    uVar1 = 2;
  }
  (**(code **)(**(long **)(this + 0x278) + 0x2a0))(*(long **)(this + 0x278),uVar1);
  uVar1 = 0;
  if (this[0x361] == (DlgPVPSetting)0x0) {
    uVar1 = 2;
  }
                    /* WARNING: Could not recover jumptable at 0x000100287df0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 0x2f0) + 0x2a0))(*(long **)(this + 0x2f0),uVar1);
  return;
}
