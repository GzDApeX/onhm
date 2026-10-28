// ==== TextParse @ 1000f5184 ====

/* QuestLog::TextParse() */

void __thiscall QuestLog::TextParse(QuestLog *this)

{
  undefined *puVar1;
  void *local_38;
  undefined8 uStack_30;
  long local_28;
  
  puVar1 = PTR_s_instance_100f7db10;
  if (((((byte)this[0x3b9] & 1) == 0) && (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0)
      ) && (*(char *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x7fc) == '\x01')) {
    local_38 = (void *)0x0;
    uStack_30 = 0;
    local_28 = 0;
    TextParserImpl::Parse
              (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)(this + 0xd0),
               (string *)&local_38);
    std::string::operator=((string *)(this + 0xd0),(string *)&local_38);
    TextParserImpl::Parse(*(TextParserImpl **)puVar1,(string *)(this + 0xe8),(string *)&local_38);
    std::string::operator=((string *)(this + 0xe8),(string *)&local_38);
    TextParserImpl::Parse(*(TextParserImpl **)puVar1,(string *)(this + 0x100),(string *)&local_38);
    std::string::operator=((string *)(this + 0x100),(string *)&local_38);
    TextParserImpl::Parse(*(TextParserImpl **)puVar1,(string *)(this + 0x178),(string *)&local_38);
    std::string::operator=((string *)(this + 0x178),(string *)&local_38);
    TextParserImpl::Parse(*(TextParserImpl **)puVar1,(string *)(this + 400),(string *)&local_38);
    std::string::operator=((string *)(this + 400),(string *)&local_38);
    TextParserImpl::Parse(*(TextParserImpl **)puVar1,(string *)(this + 0x1a8),(string *)&local_38);
    std::string::operator=((string *)(this + 0x1a8),(string *)&local_38);
    TextParserImpl::Parse(*(TextParserImpl **)puVar1,(string *)(this + 0x1c0),(string *)&local_38);
    std::string::operator=((string *)(this + 0x1c0),(string *)&local_38);
    this[0x3b9] = (QuestLog)0x1;
    if (local_28 < 0) {
      operator_delete(local_38);
    }
  }
  return;
}
