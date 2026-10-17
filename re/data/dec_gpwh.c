// ==== GetPreferredWorldHost @ 10007d164 ====

/* WebSession::GetPreferredWorldHost() const */

undefined * __thiscall WebSession::GetPreferredWorldHost(WebSession *this)

{
  long lVar1;
  
  lVar1 = 0;
  if (*(int *)(this + 0x310) - 3U < 3) {
    lVar1 = (ulong)(*(int *)(this + 0x310) - 3U) + 1;
  }
  return (&PTR_s_18_167_142_163_100e713a0)[lVar1 * 7];
}



// ==== GetPreferredWorldPort @ 10007d18c ====

/* WebSession::GetPreferredWorldPort() const */

undefined8 WebSession::GetPreferredWorldPort(void)

{
  return 0x1b63;
}



