// ==== InitCreature @ 100102424 ====

/* Creature::InitCreature(unsigned int, int) */

ulong __thiscall Creature::InitCreature(Creature *this,uint param_1,int param_2)

{
  undefined *puVar1;
  CTableCache *pCVar2;
  ulong uVar3;
  
  puVar1 = PTR_s_instance_100f7da60;
  pCVar2 = DatabaseMgr::GetTable<CreatureAppearance>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  uVar3 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,param_1,this + 0x6a0);
  if ((uVar3 & 1) == 0) {
    System::Println("no appearance for creature entry %d.");
  }
  else {
    pCVar2 = DatabaseMgr::GetTable<CreaturePrototype>(*(DatabaseMgr **)puVar1);
    (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,param_1,this + 0x760);
    SetEmoteState(this,param_2);
    *(undefined8 *)(this + 0x750) = *(undefined8 *)(this + 0x748);
  }
  return uVar3;
}
