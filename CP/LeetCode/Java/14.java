final class Solution {
    public String longestCommonPrefix(final String[] values) {
        if (values.length == 0) {
            return "";
        }
        String prefix = values[0];
        for (int i = 1; i < values.length; i++) {
            while (!values[i].startsWith(prefix)) {
                prefix = prefix.substring(0, prefix.length() - 1);
                if (prefix.isEmpty()) {
                    return "";
                }
            }
        }
        return prefix;
    }
}
