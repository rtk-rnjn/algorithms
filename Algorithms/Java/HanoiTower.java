final class HanoiTower {
    public static void solve(final int disks, final String source, final String destination, final String auxiliary) {
        if (disks == 0) {
            return;
        }
        solve(disks - 1, source, auxiliary, destination);
        System.out.println("Move disk " + disks + " from " + source + " to " + destination);
        solve(disks - 1, auxiliary, destination, source);
    }

    public static void main(final String[] args) {
        solve(3, "A", "C", "B");
    }
}
