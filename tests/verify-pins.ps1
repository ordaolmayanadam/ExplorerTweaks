# Açık Explorer pencerelerinin sol menüsünde pin ikonlarının gizli olduğunu dışarıdan, salt okunur denetler.
# Kullanım: powershell -NoProfile -ExecutionPolicy Bypass -File tests\verify-pins.ps1 [-Expect hidden|shown] [-Hwnd <CabinetWClass>]
#   -Expect : hidden (varsayılan) = ağaçta state image list yok; shown = var (ayar ya da mod kapalıyken)
#   -Hwnd   : yalnızca bu pencere (yoksa tüm Explorer pencereleri)
# Çıktı: pencere başına bir satır ve PASS (çıkış kodu 0) ya da FAIL: <neden> (çıkış kodu 1).
param(
    [ValidateSet('hidden', 'shown')][string]$Expect = 'hidden',
    [long]$Hwnd = 0
)

try { [Console]::OutputEncoding = [System.Text.Encoding]::UTF8 } catch {}

Add-Type @"
using System; using System.Collections.Generic; using System.Runtime.InteropServices; using System.Text;
public static class PinCheck {
  delegate bool EnumProc(IntPtr h, IntPtr l);
  [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc cb, IntPtr l);
  [DllImport("user32.dll")] static extern bool EnumChildWindows(IntPtr p, EnumProc cb, IntPtr l);
  [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] static extern IntPtr GetParent(IntPtr h);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
  [DllImport("user32.dll", SetLastError=true)] static extern IntPtr SendMessageTimeout(IntPtr h, int m, IntPtr w, IntPtr l, uint flags, uint timeout, out IntPtr result);

  static bool Is(IntPtr h, string name) {
    var sb = new StringBuilder(64); GetClassName(h, sb, 64);
    return sb.ToString() == name;
  }

  public static List<IntPtr> Cabinets() {
    var list = new List<IntPtr>();
    EnumWindows((h, l) => { if (Is(h, "CabinetWClass") && IsWindowVisible(h)) list.Add(h); return true; }, IntPtr.Zero);
    return list;
  }

  public static List<IntPtr> NavTrees(IntPtr top) {
    var list = new List<IntPtr>();
    EnumChildWindows(top, (h, l) => { if (Is(h, "SysTreeView32") && Is(GetParent(h), "NamespaceTreeControl")) list.Add(h); return true; }, IntPtr.Zero);
    return list;
  }

  // TVM_GETIMAGELIST(TVSIL_STATE); 0 ise pin ikonları çizilmez. Asılı bir
  // Explorer betiği kilitlemesin diye zaman aşımıyla gönderilir.
  public static long StateImageList(IntPtr tree) {
    IntPtr result;
    if (SendMessageTimeout(tree, 0x1108, (IntPtr)2, IntPtr.Zero, 2, 2000, out result) == IntPtr.Zero)
      throw new Exception("TVM_GETIMAGELIST failed or timed out (" + Marshal.GetLastWin32Error() + ")");
    return result.ToInt64();
  }
}
"@

function Fail([string]$reason) {
    Write-Output "FAIL: $reason"
    exit 1
}

try {
    $windows = if ($Hwnd) { @([IntPtr]$Hwnd) } else { @([PinCheck]::Cabinets()) }
    if ($windows.Count -eq 0) { Fail 'no File Explorer window found' }

    $checked = 0
    $wrong = 0
    foreach ($window in $windows) {
        foreach ($tree in [PinCheck]::NavTrees($window)) {
            $checked++
            $actual = if ([PinCheck]::StateImageList($tree) -eq 0) { 'hidden' } else { 'shown' }
            if ($actual -ne $Expect) { $wrong++ }
            Write-Output ("window 0x{0:X}: pin icons {1}" -f $window.ToInt64(), $actual)
        }
    }
    if ($checked -eq 0) { Fail 'no navigation tree found' }
    if ($wrong) { Fail "$wrong of $checked navigation tree(s) do not have pin icons $Expect" }
    Write-Output 'PASS'
    exit 0
}
catch {
    Fail $_.Exception.Message
}
