// ==== Init @ 100333958 ====

/* Guild_UI::gud_InfoRow::Init(gameswf::character*) */

void __thiscall Guild_UI::gud_InfoRow::Init(gud_InfoRow *this,character *param_1)

{
  undefined8 uVar1;
  long lVar2;
  
  *(character **)(this + 8) = param_1;
  uVar1 = RenderFX::Find(*(RenderFX **)(*(long *)this + 0x20),"name",param_1);
  *(undefined8 *)(this + 0x10) = uVar1;
  uVar1 = RenderFX::Find(*(RenderFX **)(*(long *)this + 0x20),"level",*(character **)(this + 8));
  *(undefined8 *)(this + 0x18) = uVar1;
  uVar1 = RenderFX::Find(*(RenderFX **)(*(long *)this + 0x20),"pclass",*(character **)(this + 8));
  *(undefined8 *)(this + 0x20) = uVar1;
  uVar1 = RenderFX::Find(*(RenderFX **)(*(long *)this + 0x20),"rank",*(character **)(this + 8));
  *(undefined8 *)(this + 0x28) = uVar1;
  lVar2 = RenderFX::Find(*(RenderFX **)(*(long *)this + 0x20),"selected",*(character **)(this + 8));
  *(long *)(this + 0x30) = lVar2;
  if (lVar2 != 0) {
    *(undefined1 *)(lVar2 + 0x103) = 0;
  }
  return;
}
