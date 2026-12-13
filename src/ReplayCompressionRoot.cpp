// The independently emitted initial tree-node setup.
struct ReplayCompressionNode { int parent, left, right; };
extern ReplayCompressionNode g_ReplayCompressionNodes[8193];
extern int g_ReplayCompressionRoot;

void __cdecl InitializeReplayCompressionRoot()
{
    g_ReplayCompressionRoot = 1;
    g_ReplayCompressionNodes[1].parent = 0x2000;
    g_ReplayCompressionNodes[1].right = 0;
    g_ReplayCompressionNodes[1].left = 0;
}
