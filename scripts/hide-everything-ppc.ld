{
  /* PPC32 clients need libc's kernel-backed 64-bit atomic compiler ABI.
     Keep these helpers public so shared IPC users resolve the same backend. */
  local: _Z*;
};
