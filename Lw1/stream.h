Stream<T> SortedTree() {
    int n = Seq.Size();
    if (n == 0) return Stream<T>(Seq);

    // Массивы для дерева: val, left, right
    T* val = new T[n];
    int* left = new int[n];
    int* right = new int[n];
    for (int i = 0; i < n; i++) { left[i] = -1; right[i] = -1; }

    int root = -1;
    int last = -1;

    // Построение дерева
    for (int i = 0; i < n; i++) {
        T x = Seq[i];
        last++;
        val[last] = x;

        if (root == -1) {
            root = last;
            continue;
        }

        int cur = root;
        while (true) {
            if (x <= val[cur]) {
                if (left[cur] == -1) { left[cur] = last; break; }
                cur = left[cur];
            } else {
                if (right[cur] == -1) { right[cur] = last; break; }
                cur = right[cur];
            }
        }
    }

    // Обход дерева в порядке возрастания
    Sequence<T> res;
    auto inorder = [&](auto&& self, int idx) -> void {
        if (idx == -1) return;
        self(self, left[idx]);
        res.Append(val[idx]);
        self(self, right[idx]);
    };
    inorder(inorder, root);

    delete[] val;
    delete[] left;
    delete[] right;

    return Stream<T>(res);
}
