// The compiler-generated cleanup is called with the parent's EBP intact.
// The local Registry lives at EBP-16. Its thiscall destructor consumes ECX.
extern "C" void RegistryDestructor();
__declspec(naked) void DestroyStartupRegistry()
{
    __asm {
        lea ecx, [ebp-16]
        jmp RegistryDestructor
    }
}
