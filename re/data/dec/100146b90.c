// ==== LoadingDirectly @ 100146b90 ====

/* StaticObject::LoadingDirectly() */

void __thiscall StaticObject::LoadingDirectly(StaticObject *this)

{
  (**(code **)(*(long *)this + 0x2a0))(this,0);
                    /* WARNING: Could not recover jumptable at 0x000100146bdc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)(this + 0x20) + 0xf8))
            (this + 0x20,
             *(undefined8 *)
              (*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x138) + 0x18) + 8));
  return;
}
