// ==== Init @ 100333b34 ====

/* Guild_UI::gud_MemberInfo::Init(BaseMenu*, gameswf::character*) */

void __thiscall
Guild_UI::gud_MemberInfo::Init(gud_MemberInfo *this,BaseMenu *param_1,character *param_2)

{
  undefined8 uVar1;
  
  *(character **)this = param_2;
  *(BaseMenu **)(this + 0x20) = param_1;
  uVar1 = RenderFX::Find(*(RenderFX **)(param_1 + 0x20),"title",param_2);
  *(undefined8 *)(this + 8) = uVar1;
  uVar1 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x20) + 0x20),"membernumber",
                         *(character **)this);
  *(undefined8 *)(this + 0x10) = uVar1;
  uVar1 = RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x20) + 0x20),"info",*(character **)this);
  *(undefined8 *)(this + 0x18) = uVar1;
  return;
}
