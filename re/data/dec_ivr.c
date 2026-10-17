// ==== IsVersionRejected @ 100bf501c ====

/* onhm_ios_auth::IsVersionRejected() */

byte onhm_ios_auth::IsVersionRejected(void)

{
  byte bVar1;
  
  std::mutex::lock();
  bVar1 = DAT_101029cf0 | DAT_101029cf1;
  std::mutex::unlock();
  return bVar1 & 1;
}



