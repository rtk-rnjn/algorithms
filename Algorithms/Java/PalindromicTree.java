import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class PalindromicTree {
    private final StringBuilder text = new StringBuilder();
    private final List<Integer> lengths = new ArrayList<>();
    private final List<Integer> links = new ArrayList<>();
    private final List<Map<Character, Integer>> edges = new ArrayList<>();
    private final List<Integer> ends = new ArrayList<>();
    private int last = 1;
    private int longestNode = 1;

    public PalindromicTree() {
        lengths.add(-1);
        lengths.add(0);
        links.add(0);
        links.add(0);
        edges.add(new HashMap<>());
        edges.add(new HashMap<>());
        ends.add(-1);
        ends.add(-1);
    }

    public PalindromicTree(final String initialText) {
        this();
        for (int i = 0; i < initialText.length(); i++) {
            addCharacter(initialText.charAt(i));
        }
    }

    public void add(final char character) {
        addCharacter(character);
    }

    private void addCharacter(final char character) {
        int position = text.length();
        text.append(character);
        int current = last;
        while (position - 1 - lengths.get(current) < 0
            || text.charAt(position - 1 - lengths.get(current)) != character) {
            current = links.get(current);
        }
        Integer existing = edges.get(current).get(character);
        if (existing != null) {
            last = existing;
            return;
        }

        int node = lengths.size();
        lengths.add(lengths.get(current) + 2);
        links.add(1);
        edges.add(new HashMap<>());
        ends.add(position);
        edges.get(current).put(character, node);
        if (lengths.get(node) > 1) {
            int suffix = links.get(current);
            while (position - 1 - lengths.get(suffix) < 0
                || text.charAt(position - 1 - lengths.get(suffix)) != character) {
                suffix = links.get(suffix);
            }
            links.set(node, edges.get(suffix).get(character));
        }
        last = node;
        if (lengths.get(node) > lengths.get(longestNode)) {
            longestNode = node;
        }
    }

    public int distinctCount() {
        return lengths.size() - 2;
    }

    public String longestPalindrome() {
        int length = lengths.get(longestNode);
        int end = ends.get(longestNode);
        return text.substring(end - length + 1, end + 1);
    }

    public List<String> palindromes() {
        List<String> result = new ArrayList<>();
        for (int node = 2; node < lengths.size(); node++) {
            int length = lengths.get(node);
            int end = ends.get(node);
            result.add(text.substring(end - length + 1, end + 1));
        }
        return result;
    }

    public static void main(final String[] args) {
        PalindromicTree tree = new PalindromicTree("ababa");
        System.out.println(tree.distinctCount() + " " + tree.longestPalindrome() + " " + tree.palindromes());
    }
}
