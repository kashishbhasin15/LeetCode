
typedef struct Node {
    int v;
    struct Node *next;
} Node;

void addEdge(Node **g, int u, int v)
{
    Node *p = malloc(sizeof(Node));
    p->v = v;
    p->next = g[u];
    g[u] = p;
}

int* sortItems(int n, int m, int* group, int groupSize,
               int** beforeItems, int beforeItemsSize,
               int* beforeItemsColSize, int* returnSize)
{
    int G = m;

    for(int i = 0; i < n; i++)
        if(group[i] == -1)
            group[i] = G++;

    Node **ig = calloc(n, sizeof(Node*));
    Node **gg = calloc(G, sizeof(Node*));

    int *id = calloc(n, sizeof(int));
    int *gd = calloc(G, sizeof(int));

    int *head = malloc(G * sizeof(int));
    int *next = malloc(n * sizeof(int));

    for(int i = 0; i < G; i++)
        head[i] = -1;

    for(int i = n - 1; i >= 0; i--)
    {
        next[i] = head[group[i]];
        head[group[i]] = i;
    }

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < beforeItemsColSize[i]; j++)
        {
            int u = beforeItems[i][j];

            addEdge(ig, u, i);

            if(group[u] == group[i])
                id[i]++;
            else
            {
                addEdge(gg, group[u], group[i]);
                gd[group[i]]++;
            }
        }
    }

    int *gq = malloc(G * sizeof(int));
    int *iq = malloc(n * sizeof(int));
    int *ans = malloc(n * sizeof(int));

    int f = 0, r = 0;

    for(int i = 0; i < G; i++)
        if(gd[i] == 0)
            gq[r++] = i;

    int pos = 0, done = 0;

    while(f < r)
    {
        int g = gq[f++];
        done++;

        int front = 0, rear = 0, members = 0;

        for(int u = head[g]; u != -1; u = next[u])
        {
            members++;

            if(id[u] == 0)
                iq[rear++] = u;
        }

        while(front < rear)
        {
            int u = iq[front++];
            ans[pos++] = u;

            for(Node *p = ig[u]; p; p = p->next)
            {
                int v = p->v;

                if(group[v] == g)
                {
                    id[v]--;

                    if(id[v] == 0)
                        iq[rear++] = v;
                }
            }
        }

        if(rear != members)
        {
            *returnSize = 0;
            return NULL;
        }

        for(Node *p = gg[g]; p; p = p->next)
        {
            gd[p->v]--;

            if(gd[p->v] == 0)
                gq[r++] = p->v;
        }
    }

    if(done != G || pos != n)
    {
        *returnSize = 0;
        return NULL;
    }

    *returnSize = n;
    return ans;
}
