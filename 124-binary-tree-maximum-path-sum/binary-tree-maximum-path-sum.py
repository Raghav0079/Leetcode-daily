class Solution(object):
    def maxPathSum(self, root):
        """
        :type root: Optional[TreeNode]
        :rtype: int
        """
        res=[root.val]
        
        def dfs(root):
            if not root:
                return 0
            
            leftmax=dfs(root.left)
            rightmax=dfs(root.right)
            leftmax=max(0,leftmax)
            rightmax=max(0,rightmax)
            # compute max path sum with split 
            res[0] = max(res[0], root.val + leftmax + rightmax)
            
            return root.val + max(leftmax, rightmax)
        
        dfs(root)
        return res[0]