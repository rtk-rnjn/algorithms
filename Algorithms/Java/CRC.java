final class CRC {
    public static long crc32(final byte[] data) {
        long crc = 0xffffffffL;
        for (byte item : data) {
            crc ^= item & 0xffL;
            for (int bit = 0; bit < 8; bit++) {
                final long mask = -(crc & 1L);
                crc = (crc >>> 1) ^ (0xedb88320L & mask);
            }
        }
        return (~crc) & 0xffffffffL;
    }

    public static void main(final String[] args) {
        System.out.printf("%08x%n", crc32("123456789".getBytes(java.nio.charset.StandardCharsets.US_ASCII)));
    }
}
