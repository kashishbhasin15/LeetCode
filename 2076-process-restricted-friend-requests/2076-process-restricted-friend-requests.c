
int find(int parent[], int x)
{
    if (parent[x] != x)
    {
        parent[x] = find(parent, parent[x]);
    }

    return parent[x];
}

bool* friendRequests(int n, int** restrictions, int restrictionsSize, int* restrictionsColSize,
                     int** requests, int requestsSize, int* requestsColSize, int* returnSize)
{
    int parent[n];

    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    bool* ans = (bool*)malloc(requestsSize * sizeof(bool));

    *returnSize = requestsSize;

    for (int i = 0; i < requestsSize; i++)
    {
        int u = requests[i][0];
        int v = requests[i][1];

        int pu = find(parent, u);
        int pv = find(parent, v);

        if (pu == pv)
        {
            ans[i] = true;
            continue;
        }

        bool possible = true;

        for (int j = 0; j < restrictionsSize; j++)
        {
            int a = find(parent, restrictions[j][0]);
            int b = find(parent, restrictions[j][1]);

            if ((a == pu && b == pv) || (a == pv && b == pu))
            {
                possible = false;
                break;
            }
        }

        if (possible)
        {
            ans[i] = true;
            parent[pu] = pv;
        }
        else
        {
            ans[i] = false;
        }
    }

    return ans;
}
