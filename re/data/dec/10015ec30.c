// ==== ~MailSystem @ 10015ec30 ====

/* WARNING: Removing unreachable block (ram,0x00010015ebd0) */
/* WARNING: Removing unreachable block (ram,0x00010015ebcc) */
/* WARNING: Removing unreachable block (ram,0x00010015ebe0) */
/* MailSystem::~MailSystem() */

MailSystem * __thiscall MailSystem::~MailSystem(MailSystem *this)

{
  MailSystem MVar1;
  long lVar2;
  
  Item::~Item((Item *)(this + 0x9e0));
  Item::~Item((Item *)(this + 0x8e0));
  Item::~Item((Item *)(this + 0x7e0));
  Item::~Item((Item *)(this + 0x6e0));
  Item::~Item((Item *)(this + 0x5e0));
  if ((char)this[0x55f] < '\0') {
    operator_delete(*(void **)(this + 0x548));
    MVar1 = this[0x547];
  }
  else {
    MVar1 = this[0x547];
  }
  if ((char)MVar1 < '\0') {
    operator_delete(*(void **)(this + 0x530));
    MVar1 = this[0x52f];
  }
  else {
    MVar1 = this[0x52f];
  }
  if ((char)MVar1 < '\0') {
    operator_delete(*(void **)(this + 0x518));
  }
  lVar2 = 0x500;
  do {
    lVar2 = lVar2 + -0x40;
  } while (lVar2 != 0);
  return this;
}
