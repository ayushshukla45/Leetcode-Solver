class Codec {
public:

    string serialize(TreeNode* root) {
        if (root == NULL) return "";

        string ans = "";
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();

            if (curr == NULL) {
                ans += "#,";
            }
            else {
                ans += to_string(curr->val) + ",";
                q.push(curr->left);
                q.push(curr->right);
            }
        }

        return ans;
    }

    TreeNode* deserialize(string data) {
        if (data == "") return NULL;

        vector<string> v;
        stringstream ss(data);
        string s;

        while (getline(ss, s, ',')) {
            v.push_back(s);
        }

        if (v[0] == "#") return NULL;

        TreeNode* root = new TreeNode(stoi(v[0]));
        queue<TreeNode*> q;
        q.push(root);

        int i = 1;

        while (!q.empty() && i < v.size()) {
            TreeNode* curr = q.front();
            q.pop();

            if (v[i] != "#") {
                curr->left = new TreeNode(stoi(v[i]));
                q.push(curr->left);
            }
            i++;

            if (i < v.size() && v[i] != "#") {
                curr->right = new TreeNode(stoi(v[i]));
                q.push(curr->right);
            }
            i++;
        }

        return root;
    }
};