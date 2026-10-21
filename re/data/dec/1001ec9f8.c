// ==== OpenNickShop @ 1001ec9f8 ====

/* DlgBuy::OpenNickShop() */

void __thiscall DlgBuy::OpenNickShop(DlgBuy *this)

{
  int iVar1;
  undefined4 uVar2;
  char acStack_a8 [128];
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  this[0x5a4] = (DlgBuy)((byte)this[0x5a4] ^ 1);
  (**(code **)(*(long *)this + 0x88))(this,0,1);
  if (*(long *)(this + 0x458) != 0) {
    *(undefined1 *)(*(long *)(this + 0x458) + 0x103) = 0;
  }
  *(undefined1 *)(*(long *)(this + 0x2e8) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 1000) + 0x103) = 0;
  uVar2 = DAT_100fe5f60;
  iVar1 = DlgStore::s_heroStone;
  if ((DlgBase::g_arrIsDataGot & 1) == 0) {
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x570),*(undefined8 *)(this + 0x580),"",DAT_100fe5f60,0,0);
  }
  else {
    *(int *)(this + 0x588) = DlgStore::s_heroStone;
    CStringManager::FormatNumber(iVar1,acStack_a8,0x80);
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x570),*(undefined8 *)(this + 0x580),acStack_a8,uVar2,0,0);
  }
  DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x398),0));
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
