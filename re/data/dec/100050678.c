// ==== FUN_100050678 @ 100050678 ====

long FUN_100050678(ulonglong param_1)

{
  long lVar1;
  
  lVar1 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,param_1);
  if ((lVar1 != 0) && (((**(uint **)(lVar1 + 0x18) ^ 0xffffffff) & 0x40a) != 0)) {
    lVar1 = 0;
  }
  return lVar1;
}
