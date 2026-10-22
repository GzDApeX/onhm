// ==== SetState @ 100391728 ====

/* CRandDungeon::SetState(e_dungeonState) */

void __thiscall CRandDungeon::SetState(CRandDungeon *this,int param_2)

{
  long lVar1;
  
  *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
  if (param_2 == 2) {
    *(undefined4 *)(this + 0x1c) = 0;
  }
  else {
    if (param_2 == 1) {
      *(undefined4 *)(this + 0x18) = 0;
      *(undefined4 *)this = 1;
      return;
    }
    if (param_2 == 0) {
      *(undefined4 *)this = 0;
      *(undefined8 *)(this + 8) = 0xffffffffffffffff;
      *(undefined8 *)(this + 0x28) = 0;
      *(undefined4 *)(this + 0x30) = 0;
      if ((*(ObjectMgr **)PTR_s_instance_100f7dbe0 != (ObjectMgr *)0x0) &&
         (lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar1 != 0)) {
        *(undefined8 *)(this + 0x28) = *(undefined8 *)(lVar1 + 8);
      }
      *(undefined8 *)(this + 0x38) = 0;
      *(undefined4 *)(this + 0x40) = 0;
      *(undefined8 *)(this + 0x48) = 0;
      *(undefined4 *)(this + 0x50) = 0;
      *(undefined8 *)(this + 0x58) = 0;
      *(undefined4 *)(this + 0x60) = 0;
      *(undefined4 *)this = 0;
      return;
    }
  }
  *(int *)this = param_2;
  return;
}
