// ==== Update @ 100316fe4 ====

/* DlgTrade::Update(int) */

void __thiscall DlgTrade::Update(DlgTrade *this,int param_1)

{
  undefined *puVar1;
  long lVar2;
  undefined8 uVar3;
  DlgTrade DVar4;
  int iVar5;
  long lVar6;
  long lVar7;
  
  DlgBase::Update((DlgBase *)this,param_1);
  lVar6 = *(long *)(this + 1000);
  if ((lVar6 != 0) && (*(long *)(lVar6 + 0x278) != *(long *)(this + 0x3f0))) {
    (**(code **)(*(long *)this + 0x140))(this);
    *(undefined8 *)(this + 0x3f0) = *(undefined8 *)(lVar6 + 0x278);
  }
  puVar1 = PTR_s_instance_100f7dbe0;
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
  if (((*(byte *)(lVar6 + 0x89d8) & 1) == 0) && (*(char *)(lVar2 + 0x8990) != '\x01')) {
    lVar6 = 0x280;
  }
  else {
    DVar4 = this[0x3d8];
    if (this[0x3d9] == (DlgTrade)0x1) {
      if ((byte)DVar4 < 0xf5) {
        DVar4 = (DlgTrade)((char)DVar4 + 10);
        this[0x3d8] = DVar4;
      }
      else {
        DVar4 = (DlgTrade)0xff;
        *(undefined2 *)(this + 0x3d8) = 0xff;
      }
    }
    else if ((byte)DVar4 < 0x5b) {
      *(undefined2 *)(this + 0x3d8) = 0x150;
      DVar4 = (DlgTrade)0x50;
    }
    else {
      DVar4 = (DlgTrade)((char)DVar4 - 10);
      this[0x3d8] = DVar4;
    }
    lVar6 = *(long *)(this + 0x280);
    *(undefined1 *)(lVar6 + 0x103) = 1;
    lVar7 = *(long *)PTR_s_instance_100f7db78;
    iVar5 = 0x84d;
    if (*(char *)(lVar2 + 0x8990) == '\0') {
      iVar5 = 0x5f0;
    }
    uVar3 = CStringManager::GetString(iVar5);
    BaseMenu::SetSWFText
              ((BaseMenu *)(lVar7 + 8),lVar6,uVar3,(uint)(byte)DVar4 * 0x10101 | 0xff000000,0,0);
    *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 0;
    lVar6 = 0x2b8;
  }
  *(undefined1 *)(*(long *)(this + lVar6) + 0x103) = 0;
  return;
}
