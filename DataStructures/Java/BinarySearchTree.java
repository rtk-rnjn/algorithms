import java.util.ArrayList;
import java.util.List;

public final class BinarySearchTree {
    private static final class Node {
        private final int value;
        private Node left;
        private Node right;

        Node(final int newValue) {
            value = newValue;
        }
    }

    private Node root;

    public void insert(final int value) {
        if (root == null) {
            root = new Node(value);
            return;
        }
        Node current = root;
        while (true) {
            if (value == current.value) {
                return;
            }
            if (value < current.value) {
                if (current.left == null) {
                    current.left = new Node(value);
                    return;
                }
                current = current.left;
            } else {
                if (current.right == null) {
                    current.right = new Node(value);
                    return;
                }
                current = current.right;
            }
        }
    }

    public boolean contains(final int value) {
        Node current = root;
        while (current != null) {
            if (value == current.value) {
                return true;
            }
            current = value < current.value ? current.left : current.right;
        }
        return false;
    }

    public List<Integer> inorder() {
        List<Integer> values = new ArrayList<>();
        inorder(root, values);
        return values;
    }

    private void inorder(final Node node, final List<Integer> values) {
        if (node != null) {
            inorder(node.left, values);
            values.add(node.value);
            inorder(node.right, values);
        }
    }

    public static void main(final String[] args) {
        BinarySearchTree tree = new BinarySearchTree();
        for (int value : new int[] {5, 3, 7, 3}) {
            tree.insert(value);
        }
        System.out.println(tree.inorder());
    }
}
