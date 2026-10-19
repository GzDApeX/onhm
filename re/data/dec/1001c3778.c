// ==== RegisterDisplayCallback @ 1001c3778 ====

/* DlgAuction::RegisterDisplayCallback(void (*)(gameswf::render_state&, void*)) */

void __thiscall
DlgAuction::RegisterDisplayCallback(DlgAuction *this,_func_void_render_state_ptr_void_ptr *param_1)

{
  (**(code **)(**(long **)(this + 600) + 0xb0))();
  (**(code **)(**(long **)(this + 0x260) + 0xb0))(*(long **)(this + 0x260),param_1);
                    /* WARNING: Could not recover jumptable at 0x0001001c37c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 0x268) + 0xb0))(*(long **)(this + 0x268),param_1);
  return;
}
