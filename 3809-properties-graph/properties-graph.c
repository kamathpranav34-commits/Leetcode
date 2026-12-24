int numberOfComponents(int** properties, int propertiesSize,
                       int* propertiesColSize, int k) {

    int n = propertiesSize;
    int parent[100];
    int size[100];

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        size[i] = 1;
    }

    // Compare every pair of properties
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            int inB[101] = {0};
            int seen[101] = {0};
            int common = 0;

            // Mark elements of second array
            for (int b = 0; b < propertiesColSize[j]; b++) {
                inB[properties[j][b]] = 1;
            }

            // Count distinct common elements
            for (int a = 0; a < propertiesColSize[i]; a++) {
                int x = properties[i][a];

                if (inB[x] && !seen[x]) {
                    common++;
                    seen[x] = 1;
                }
            }

            // Union if common elements >= k
            if (common >= k) {

                int x = i;
                while (parent[x] != x)
                    x = parent[x];

                int y = j;
                while (parent[y] != y)
                    y = parent[y];

                if (x != y) {
                    if (size[x] < size[y]) {
                        int temp = x;
                        x = y;
                        y = temp;
                    }

                    parent[y] = x;
                    size[x] += size[y];
                }
            }
        }
    }

    // Count connected components
    int count = 0;

    for (int i = 0; i < n; i++) {
        int x = i;

        while (parent[x] != x)
            x = parent[x];

        if (x == i)
            count++;
    }

    return count;
}