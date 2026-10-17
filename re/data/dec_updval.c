// ==== LoadUpdateValueFromPacket @ 1001269d4 ====

/* Object::LoadUpdateValueFromPacket(INetPacket&) */

void __thiscall Object::LoadUpdateValueFromPacket(Object *this,INetPacket *param_1)

{
  ulong uVar1;
  CBitMask aCStack_68 [56];
  
  CBitMask::CBitMask(aCStack_68);
  CBitMask::Init(aCStack_68,param_1);
  for (uVar1 = CBitMask::FindFirst(aCStack_68); uVar1 != 0xffffffffffffffff;
      uVar1 = CBitMask::FindNext(aCStack_68,uVar1)) {
    SetU32Value(this,(uint)uVar1,param_1);
  }
  CBitMask::~CBitMask(aCStack_68);
  return;
}



