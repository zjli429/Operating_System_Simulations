#include "call.h"

const char *HD = "HD";

int read_HD_at(int fd, off_t offset, void *buf, size_t count) //reading the relevant position in fd into buffer and checking if success.
{
    if (lseek(fd, offset, SEEK_SET) == -1)
    {
        return -1;
    }
    if (read(fd, buf, count) != (ssize_t)count)
    {
        return -1;
    }
    return 0;
}

int get_inode(int fd, int i_number, inode *inode) //getting the i_number th inode from the relevant position in fd 
{//the inode here is the "buffer" we fill with inode data, int returned is success?
    if (i_number < 0 || i_number >= MAX_INODE)
    {
        return -1;
    }
    off_t offset = I_OFFSET + i_number * sizeof(*inode);
    if (read_HD_at(fd, offset, inode, sizeof(*inode)) == -1)
    {
        return -1;
    }
    return 0;
}

int get_block_pos(int fd, int blk_num, inode *inode){//where is the blk_num th block of data mapped by inode?
    if (blk_num < 0) return -1;
    if (blk_num < 2) return inode->direct_blk[blk_num];
    else{
        int indirect_blk_num = blk_num - 2;
        if(indirect_blk_num >= BLK_SIZE/(int)sizeof(int)) return -1;
        off_t offset = D_OFFSET + inode->indirect_blk * BLK_SIZE + indirect_blk_num * sizeof(int);
        int blk_pos;
        if(read_HD_at(fd, offset, &blk_pos, sizeof(int)) == -1){
            return -1;
        }
        return blk_pos;
    }
}
int read_inode_data(int fd, inode *inode, int offset, void *buf, int count)
//read offset to offset + count bytes of data from the file represented by inode i
//handels on direct/indirect and cross block reading
//the data count should already be checked to be within file size.
{
    if(offset < 0 || count < 0) return -1;
    int bytes_read = 0;
    while(bytes_read < count)
    {
        int i = (offset + bytes_read) / BLK_SIZE;
        int offset_in_blk = (offset + bytes_read) % BLK_SIZE;

        int blk_pos = get_block_pos(fd, i, inode);
        if (blk_pos == -1) return -1;
        int bytes_to_read = (count - bytes_read < BLK_SIZE - offset_in_blk) ? (count - bytes_read) : (BLK_SIZE - offset_in_blk);//read till end of blk or remaining cnt
        off_t read_offset = D_OFFSET + blk_pos * BLK_SIZE + offset_in_blk;
        if(read_HD_at(fd, read_offset, (char*)buf + bytes_read, bytes_to_read) == -1) return -1;
        bytes_read += bytes_to_read;
    }
    return bytes_read;
}

int find_in_dir (int fd, inode *dir_inode, char *filename)//retrieve the inode number of the file with filename and current directory inode
{
    if(dir_inode->f_type != 1)//check if is a directory
    {
        return -1;
    }
    //whre is the beginning for the directory data block?
    //off_t offset = D_OFFSET + dir_inode->direct_blk[0] * BLK_SIZE;//# direct block [0] th block of data section
    DIR_NODE dir_node;
    for(int i = 0; i < dir_inode->sub_f_num; i++)//iterate through the directory entries
    {
        //if(read_HD_at(fd, offset + i * sizeof(DIR_NODE), &dir_node, sizeof(DIR_NODE)) == -1)
        if(read_inode_data(fd, dir_inode, i * sizeof(DIR_NODE), &dir_node, sizeof(DIR_NODE)) == -1)
        {
            return -1;
        }
        if(strcmp(dir_node.f_name, filename) == 0)
        {
            return dir_node.i_number;
        }
    }
    return -1;
}

int open_t(char *pathname)
{
    //(void)pathname;
    /* TODO: implement pathname lookup. */
    //how? parse pathname and go thru find in dir 
    if(pathname == NULL || pathname[0] != '/') return -1; 
    int fd = open(HD, O_RDONLY);
    if (fd == -1) return -1;
    inode inode;
    int cur_inode_num = 0; 
    // parse
    char path[strlen(pathname) + 1];
    strcpy(path, pathname);
    char *token = strtok(path, "/");
    while (token != NULL){
        if (get_inode(fd, cur_inode_num, &inode) == -1) {//copy inode contents into inode struct
            close(fd);
            return -1;
        }
        cur_inode_num = find_in_dir(fd, &inode, token);//find next inode num
        if (cur_inode_num == -1) {
            close(fd);
            return -1;
        }
        token = strtok(NULL, "/");
    }
    close(fd);
    return cur_inode_num;
}

int read_t(int i_number, int offset, void *buf, int count)
{
    inode inode;
    int fd = open(HD, O_RDONLY);
    if (fd == -1) return -1;
    if (get_inode(fd, i_number, &inode) == -1) {
        close(fd);
        return -1;
    }
    if(offset<0 || count<0 || i_number<0 || (buf == NULL && count>0) || inode.f_type != 0 || inode.f_size <0) {
        close(fd);
        return -1;
    }
    if(count > inode.f_size - offset) {
        count = inode.f_size - offset;
    }
    if(count <= 0){
        close(fd);
        return 0;
    }
    if (read_inode_data(fd, &inode, offset, buf, count) == -1) {
        close(fd);
        return -1;
    }
    close(fd);
    return count;

    /* TODO: implement reading file contents. */

}

/* You may add helper functions here; only open_t() and read_t() may call them. */
