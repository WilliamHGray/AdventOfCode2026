import z3;

def addToMap(node, nodes):
    if node not in nodes:
        nodes[node] = (z3.Real(f'{node}_x'),z3.Real(f'{node}_y'));

    return nodes[node];

def main():
    file = open("AOC.txt",'r');
    lines = file.read().splitlines();
        
    nodes = dict();
    solver = z3.Solver();
    for line in lines:
        if "between" in line:
            parts = line.split(' ');
            node = parts[0];

            firstNode = parts[3];
            secondNode = parts[5];

            target = addToMap(node,nodes);
            first = addToMap(firstNode,nodes);
            second = addToMap(secondNode,nodes);

            solver.add(target[0]==(first[0]+second[0])/2);
            solver.add(target[1]==(first[1]+second[1])/2);

        elif "from" in line:
            parts = line.split(' ');
            node = parts[0];
            
            startNode = parts[4];
            rel = parts[2].split(',');

            target = addToMap(node,nodes);
            source = addToMap(startNode,nodes);

            solver.add(target[0]==source[0]+int(rel[0]));
            solver.add(target[1]==source[1]+int(rel[1]));

        else:
            parts = line.split(' ');
            node = parts[0];
            coord = parts[3].split(',');

            target = addToMap(node,nodes);
            solver.add(target[0]==int(coord[0]));
            solver.add(target[1]==int(coord[1]));

    if solver.check() == z3.sat:
        model = solver.model();

        X_x, X_y = addToMap('X',nodes);
        X1=model.evaluate(X_x);
        Y1=model.evaluate(X_y);

        print(str(X1) + "," + str(Y1));

main();