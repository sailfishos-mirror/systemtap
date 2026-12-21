/* Force a large read-only LOAD segment so mold emits a PT_LOAD with
   p_vaddr != p_offset. */
const char mold_padding[700000] = { 1 };

__attribute__((noinline))
int target_func(int x)
{
  return mold_padding[x % sizeof(mold_padding)] + x;
}

int main(void)
{
  return target_func(1) == 1 ? 0 : 1;
}
