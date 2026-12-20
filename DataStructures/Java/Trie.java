import java.util.HashMap;
import java.util.Map;

public final class Trie {
    private static final class Node {
        private final Map<Character, Node> children = new HashMap<>();
        private boolean terminal;
    }

    private final Node root = new Node();

    public void insert(final String word) {
        Node current = root;
        for (char character : word.toCharArray()) {
            current = current.children.computeIfAbsent(character, key -> new Node());
        }
        current.terminal = true;
    }

    public boolean search(final String word) {
        Node node = find(word);
        return node != null && node.terminal;
    }

    public boolean startsWith(final String prefix) {
        return find(prefix) != null;
    }

    private Node find(final String text) {
        Node current = root;
        for (char character : text.toCharArray()) {
            current = current.children.get(character);
            if (current == null) {
                return null;
            }
        }
        return current;
    }

    public static void main(final String[] args) {
        Trie trie = new Trie();
        trie.insert("tree");
        System.out.println(trie.search("tree") + " " + trie.startsWith("tr"));
    }
}
