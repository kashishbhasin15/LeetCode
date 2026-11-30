class Solution(object):
    def twoSum(self, nums, target):
        """
        :type nums: List[int]
        :type target: int
        :rtype: List[int]
        """

        pos1=0
        pos2=0

        for i in range(0,len(nums)):
            num=target-nums[i]
            if num in nums:
              for j in range(0,len(nums)):
                if num==nums[j] and i!=j:
                    pos1=i
                    pos2=j
            else:
                continue

        a=[pos2,pos1]
        return a
        