// ==== onDragged @ 10025017c ====

/* DlgLeaderBoard::onDragged(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgLeaderBoard::onDragged
          (DlgLeaderBoard *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  bool bVar1;
  byte bVar2;
  long lVar3;
  
  lVar3 = *(long *)(this + 0x260);
  if (param_2 == *(character **)(lVar3 + 0x48)) {
    bVar1 = false;
  }
  else {
    bVar1 = param_2 != *(character **)(lVar3 + 0x50) && param_2 != *(character **)(this + 0x358);
  }
  if (param_2 == *(character **)(lVar3 + 0xb8)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0xc0) & bVar1;
  }
  if (param_2 == *(character **)(lVar3 + 0x128)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x130) & bVar2;
  }
  if (param_2 == *(character **)(lVar3 + 0x198)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x1a0) & bVar2;
  }
  if (param_2 == *(character **)(lVar3 + 0x208)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x210) & bVar2;
  }
  if (param_2 == *(character **)(lVar3 + 0x278)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x280) & bVar2;
  }
  if (param_2 == *(character **)(lVar3 + 0x2e8)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x2f0) & bVar2;
  }
  if (param_2 == *(character **)(lVar3 + 0x358)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x360) & bVar2;
  }
  if (param_2 == *(character **)(lVar3 + 0x3c8)) {
    bVar2 = 0;
  }
  else {
    bVar2 = param_2 != *(character **)(lVar3 + 0x3d0) & bVar2;
  }
  if ((param_2 != *(character **)(lVar3 + 0x438)) &&
     ((bool)(param_2 != *(character **)(lVar3 + 0x440) & bVar2))) {
    ScrollCycle::onDragged(*(ScrollCycle **)(this + 0x228),param_1,param_2,param_3,param_4);
    return;
  }
  return;
}
