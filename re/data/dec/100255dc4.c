// ==== ReturnToLogin @ 100255dc4 ====

/* ReturnToLogin(void*) */

void ReturnToLogin(void *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = PTR_s_instance_100f7db80;
  if (*(char **)(*(long *)PTR_s_instance_100f7db80 + 600) != (char *)0x0) {
    DlgLogin::InvalidateRuntimeGameSession(*(char **)(*(long *)PTR_s_instance_100f7db80 + 600));
  }
  puVar1 = PTR_s_instance_100f7da70;
  CGameSession::LeaveLobby(*(CGameSession **)PTR_s_instance_100f7da70);
  WebSession::Reset(*(WebSession **)PTR_s_instance_100f7da58);
  (**(code **)(**(long **)puVar1 + 0x20))();
                    /* WARNING: Could not recover jumptable at 0x000100255e34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)puVar2 + 0x38))(*(long **)puVar2,3,1);
  return;
}
