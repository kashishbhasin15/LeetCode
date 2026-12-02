int find(int *p,int x){
    return p[x]==x?x:(p[x]=find(p,p[x]));
}

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n=strlen(s);

    int *p=malloc(n*sizeof(int));
    for(int i=0;i<n;i++) p[i]=i;

    for(int i=0;i<pairsSize;i++){
        int a=find(p,pairs[i][0]);
        int b=find(p,pairs[i][1]);
        if(a!=b) p[a]=b;
    }

    int cnt[n][26];
    memset(cnt,0,sizeof(cnt));

    for(int i=0;i<n;i++)
        cnt[find(p,i)][s[i]-'a']++;

    char *ans=malloc(n+1);

    for(int i=0;i<n;i++){
        int r=find(p,i);
        for(int c=0;c<26;c++){
            if(cnt[r][c]){
                ans[i]='a'+c;
                cnt[r][c]--;
                break;
            }
        }
    }

    ans[n]='\0';
    free(p);
    return ans;
}