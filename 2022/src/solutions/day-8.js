function input(input_data)
{
    const rows = input_data.split("\n")

    let x_max = 0
    let y_max = 0

    const raw_trees_matrix = rows.map((row, y) => {
        y_max = y
        return row.split("").map((tree, x) => {
            x_max = x
            return { height: parseInt(tree), x: x, y: y, visible: false, score: 0 }
        })
    })

    const tree_list = []

    raw_trees_matrix.forEach(row => {
        row.forEach(tree => {
            tree_list.push(tree)
        })
    })

    return tree_list
}

export function part_one(input_data)
{
    const tree_list = input(input_data)

    tree_list.forEach(tree => { // PART 1
        const { x, y } = tree
        if(!tree.visible) {
            const higher_in_column = tree_list
            .filter(c_tree => c_tree.y === y)
            .filter(c_tree => c_tree.height >= tree.height)
            .filter(c_tree => c_tree !== tree)
        
            const higher_in_row = tree_list
            .filter(r_tree => r_tree.x === x)
            .filter(r_tree => r_tree.height >= tree.height)
            .filter(r_tree => r_tree !== tree)

            const top_of_tree = higher_in_row.filter(c_tree => c_tree.y < y).sort((a, b) => b.y - a.y)
            const bottom_of_tree = higher_in_row.filter(c_tree => c_tree.y > y).sort((a, b) => a.y - b.y)
            const left_of_tree = higher_in_column.filter(r_tree => r_tree.x < x).sort((a, b) => b.x - a.x)
            const right_of_tree = higher_in_column.filter(r_tree => r_tree.x > x).sort((a, b) => a.x - b.x)

            if(top_of_tree.length === 0){ tree.visible = true }
            if(bottom_of_tree.length === 0){ tree.visible = true }
            if(left_of_tree.length === 0){ tree.visible = true }
            if(right_of_tree.length === 0){ tree.visible = true }
        }
    })

    return tree_list.filter(tree => tree.visible === true).length
}

export function part_two(input_data)
{
    const tree_list = input(input_data)

    tree_list.forEach(tree => { // PART 2
        const { x, y } = tree

        const higher_in_column = tree_list
        .filter(c_tree => c_tree.y === y)
        .filter(c_tree => c_tree !== tree)
    
        const higher_in_row = tree_list
        .filter(r_tree => r_tree.x === x)
        .filter(r_tree => r_tree !== tree)

        const top_of_tree = higher_in_row.filter(c_tree => c_tree.y < y).sort((a, b) => b.y - a.y)
        const bottom_of_tree = higher_in_row.filter(c_tree => c_tree.y > y).sort((a, b) => a.y - b.y)
        const left_of_tree = higher_in_column.filter(r_tree => r_tree.x < x).sort((a, b) => b.x - a.x)
        const right_of_tree = higher_in_column.filter(r_tree => r_tree.x > x).sort((a, b) => a.x - b.x)

        const visibility = { top: 0, bottom: 0, left: 0, right: 0 }
    
        // visibility.top++
        for(const s_tree of top_of_tree) {
            visibility.top++
            if(s_tree.height >= tree.height){ break }
        }

        // visibility.bottom++
        for(const s_tree of bottom_of_tree) {
            visibility.bottom++
            if(s_tree.height >= tree.height){ break }
        }

        // visibility.left++
        for(const s_tree of left_of_tree) {
            visibility.left++
            if(s_tree.height >= tree.height){ break }
        }

        // visibility.right++
        for(const s_tree of right_of_tree) {
            visibility.right++
            if(s_tree.height >= tree.height){ break }
        }

        tree.score = visibility.top * visibility.bottom * visibility.left * visibility.right

        // console.log("Tree:", tree)
        // console.log("Visibility( Top:", visibility.top, "Bottom:", visibility.bottom, "Left:", visibility.left, "Right:", visibility.right, ")")
        // console.log("Top:", top_of_tree)
        // console.log("Bottom:", bottom_of_tree)
        // console.log("Left:", left_of_tree)
        // console.log("right:", right_of_tree)
        // console.log("----------------------------------")
    })

    return tree_list.map(tree => tree.score).sort((a, b) => b - a)[0]
}
