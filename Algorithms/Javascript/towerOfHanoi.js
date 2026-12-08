const towerOfHanoi = (disks, source, destination, auxiliary, moves = []) => {
    if (disks === 0) return moves;
    towerOfHanoi(disks - 1, source, auxiliary, destination, moves);
    moves.push(`Move disk ${disks} from ${source} to ${destination}`);
    towerOfHanoi(disks - 1, auxiliary, destination, source, moves);
    return moves;
};

console.log(towerOfHanoi(3, 'A', 'C', 'B'));
