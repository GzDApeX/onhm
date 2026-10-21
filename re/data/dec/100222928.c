// ==== SetItem @ 100222928 ====

/* DlgGoodsDesc::SetItem(Item&, int, int, DlgGoodsDesc::eStyle, unsigned long long) */

void __thiscall
DlgGoodsDesc::SetItem
          (DlgGoodsDesc *this,Item *param_1,undefined4 param_2,undefined4 param_3,undefined8 param_5
          ,undefined8 param_6)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  undefined4 uVar4;
  DlgBuy *this_00;
  ItemPrototype *pIVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  
  if ((*(long *)(this + 8) != 0) && (*(char *)(*(long *)(this + 8) + 0x103) == '\x01')) {
    (**(code **)(*(long *)this + 0x88))(this,0,1);
  }
  *(undefined8 *)(this + 0x600) = param_6;
  _AdjustControlPad(this,param_1,param_5);
  *(undefined4 *)(this + 0x610) = param_2;
  *(undefined4 *)(this + 0x614) = param_3;
  *(int *)(this + 0x5e8) = (int)param_5;
  Object::operator=((Object *)(this + 0x4e8),(Object *)param_1);
  uVar6 = *(undefined8 *)(param_1 + 0x30);
  uVar7 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x510) = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(this + 0x508) = uVar7;
  *(undefined8 *)(this + 0x518) = uVar6;
  std::string::operator=((string *)(this + 0x520),(string *)(param_1 + 0x38));
  uVar7 = *(undefined8 *)(param_1 + 0x58);
  uVar6 = *(undefined8 *)(param_1 + 0x50);
  uVar8 = *(undefined8 *)(param_1 + 0x60);
  uVar10 = *(undefined8 *)(param_1 + 0x78);
  uVar9 = *(undefined8 *)(param_1 + 0x70);
  *(undefined8 *)(this + 0x550) = *(undefined8 *)(param_1 + 0x68);
  *(undefined8 *)(this + 0x548) = uVar8;
  *(undefined8 *)(this + 0x560) = uVar10;
  *(undefined8 *)(this + 0x558) = uVar9;
  *(undefined8 *)(this + 0x540) = uVar7;
  *(undefined8 *)(this + 0x538) = uVar6;
  uVar7 = *(undefined8 *)(param_1 + 0x88);
  uVar6 = *(undefined8 *)(param_1 + 0x80);
  uVar9 = *(undefined8 *)(param_1 + 0x98);
  uVar8 = *(undefined8 *)(param_1 + 0x90);
  uVar10 = *(undefined8 *)(param_1 + 0xa0);
  uVar12 = *(undefined8 *)(param_1 + 0xb8);
  uVar11 = *(undefined8 *)(param_1 + 0xb0);
  *(undefined8 *)(this + 0x590) = *(undefined8 *)(param_1 + 0xa8);
  *(undefined8 *)(this + 0x588) = uVar10;
  *(undefined8 *)(this + 0x5a0) = uVar12;
  *(undefined8 *)(this + 0x598) = uVar11;
  *(undefined8 *)(this + 0x570) = uVar7;
  *(undefined8 *)(this + 0x568) = uVar6;
  *(undefined8 *)(this + 0x580) = uVar9;
  *(undefined8 *)(this + 0x578) = uVar8;
  uVar7 = *(undefined8 *)(param_1 + 200);
  uVar6 = *(undefined8 *)(param_1 + 0xc0);
  uVar9 = *(undefined8 *)(param_1 + 0xd8);
  uVar8 = *(undefined8 *)(param_1 + 0xd0);
  uVar11 = *(undefined8 *)(param_1 + 0xe8);
  uVar10 = *(undefined8 *)(param_1 + 0xe0);
  uVar12 = *(undefined8 *)(param_1 + 0xec);
  *(undefined8 *)(this + 0x5dc) = *(undefined8 *)(param_1 + 0xf4);
  *(undefined8 *)(this + 0x5d4) = uVar12;
  *(undefined8 *)(this + 0x5c0) = uVar9;
  *(undefined8 *)(this + 0x5b8) = uVar8;
  *(undefined8 *)(this + 0x5d0) = uVar11;
  *(undefined8 *)(this + 0x5c8) = uVar10;
  *(undefined8 *)(this + 0x5b0) = uVar7;
  *(undefined8 *)(this + 0x5a8) = uVar6;
  this[0x5ec] = (DlgGoodsDesc)0x1;
  if ((int)param_5 == 1) {
    this_00 = *(DlgBuy **)(*(long *)PTR_s_instance_100f7db78 + 0x380);
    *(undefined4 *)(this + 0x5f0) = *(undefined4 *)(this_00 + 0x2d8);
    *(undefined4 *)(this + 0x5f4) = *(undefined4 *)(this_00 + 0x444);
    uVar4 = DlgBuy::GetGoodsPage(this_00);
    *(undefined4 *)(this + 0x5f8) = uVar4;
  }
  pIVar5 = (ItemPrototype *)Item::GetProto(param_1);
  uVar1 = *(uint *)(param_1 + 0x28);
  if ((pIVar5 != (ItemPrototype *)0x0) && ((uVar1 == 0 || (*(int *)(this + 0x5e8) == 2)))) {
    uVar4 = *(undefined4 *)(param_1 + 0x24);
    *(undefined4 *)(this + 0x4e4) = uVar4;
    *(undefined4 *)(this + 0x4e0) = uVar4;
    ShowItemInfo(this,pIVar5);
    return;
  }
  *(undefined4 *)(this + 0x4e4) = 0;
  puVar3 = PTR_s_instance_100f7da70;
  uVar2 = *(uint *)(param_1 + 0x24);
  *(uint *)(this + 0x4e0) = uVar2;
  CGameSession::SendQueryItemProto(*(CGameSession **)puVar3,uVar2,uVar1,0x2b);
  return;
}
